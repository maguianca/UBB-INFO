# Raport Tehnic - Sistem de Planificare Rute Transport Logistic

**Disciplina:** Programare Paralelă și Distribuită  
**Proiect:** Server Multi-threaded pentru Gestiunea Rezervărilor de Vehicule

---

## 1. Arhitectura Sistemului

### 1.1 Componente Principale

Sistemul este construit pe o arhitectură **client-server** distribuită, folosind comunicare prin socket-uri TCP și serializare Java pentru transferul obiectelor.

```
┌─────────────────┐     TCP/IP      ┌──────────────────────────────────────┐
│     Client      │ ◄─────────────► │              Server                  │
│  (Load Gen.)    │   Socket I/O    │                                      │
│                 │                 │  ┌────────────────┐ ┌──────────────┐ │
│ ExecutorService │                 │  │ ConnectionPool │ │  WorkerPool  │ │
│ (CachedThread)  │                 │  │   (READER_T)   │ │  (WORKER_T)  │ │
└─────────────────┘                 │  └────────────────┘ └──────────────┘ │
                                    │          │                 │         │
                                    │          ▼                 ▼         │
                                    │  ┌─────────────────────────────────┐ │
                                    │  │    Structuri de Date Partajate  │ │
                                    │  │  • inventory (ConcurrentHashMap)│ │
                                    │  │  • orders (ConcurrentHashMap)   │ │
                                    │  └─────────────────────────────────┘ │
                                    │                                      │
                                    │  ┌────────────────────────────────┐  │
                                    │  │     AuditScheduler (Periodic)  │  │
                                    │  └────────────────────────────────┘  │
                                    └──────────────────────────────────────┘
```

### 1.2 Module

| Modul | Descriere |
|-------|-----------|
| **Server.java** | Nucleul aplicației: gestionarea conexiunilor, procesarea cererilor, audit periodic |
| **Client.java** | Generator de încărcare cu măsurare latență și throughput |
| **Order.java** | Entitate pentru comenzi (rezervări de vehicule) |
| **Request.java** | Obiect serializabil pentru cereri (RESERVE/CONFIRM) |
| **Response.java** | Obiect serializabil pentru răspunsuri |
| **VehicleType.java** | Enum cu tipuri de vehicule și caracteristici |
| **Config.java** | Configurație externalizată (config.properties) |

---

## 2. Decizii de Sincronizare

### 2.1 Structuri Thread-Safe

Am utilizat colecții concurente din `java.util.concurrent` pentru a evita sincronizarea explicită acolo unde este posibil:

```java
// Inventar: Map<DepotId, Map<VehicleType, AtomicInteger>>
private static final Map<Integer, Map<VehicleType, AtomicInteger>> inventory = new ConcurrentHashMap<>();

// Comenzi active
private static final Map<Long, Order> orders = new ConcurrentHashMap<>();
```

**Justificare:**
- `ConcurrentHashMap` oferă acces thread-safe fără blocare globală
- `AtomicInteger` pentru stocuri permite operații atomice (decrementare/incrementare)

### 2.2 Operații Atomice - Compare-And-Set (CAS)

Pentru rezervarea vehiculelor, am implementat un pattern **lock-free** bazat pe CAS:

```java
while (true) {
    int current = count.get();
    if (current <= 0)
        return new Response(false, "Nu sunt vehicule disponibile", 0, 0);
    if (count.compareAndSet(current, current - 1))
        break;
}
```

**Avantaje:**
- **Non-blocking**: Thread-urile nu se blochează așteptând lock-uri
- **Performanță ridicată** sub concurență: evită overhead-ul de sincronizare
- **Corectitudine**: garantează că nu se poate face over-booking

### 2.3 Sincronizare pe Obiect Individual

Pentru confirmări și audit, sincronizarea se face **per comandă** pentru a evita race conditions:

```java
synchronized (order) {
    if (orders.get(req.orderId) == null) {
        return new Response(false, "Comanda a fost anulata intre timp", req.orderId, 0);
    }
    if (System.currentTimeMillis() - order.reservationTime > Config.getTimeoutSignMs()) {
        return new Response(false, "Timp expirat! Rezervare anulata.", req.orderId, 0);
    }
    order.confirmed = true;
}
```

**Motivație:**
- Auditul și Confirmarea pot rula simultan pe comenzi diferite
- Sincronizarea pe `order` asigură **non-interferență** doar pentru aceeași comandă
- Granularitate fină → paralelism maxim

### 2.4 Lock-uri Explicite pentru I/O

Pentru operațiile de scriere în fișiere (orders.txt, contracts.txt, etc.), am folosit `ReentrantLock`:

```java
private static final ReentrantLock contractsLock = new ReentrantLock();

private static void saveContract(Order order) {
    contractsLock.lock();
    try (BufferedWriter writer = new BufferedWriter(...)) {
        writer.write(line);
    } finally {
        contractsLock.unlock();
    }
}
```

**Justificare:**
- Operațiile de scriere nu sunt thread-safe
- Un singur lock per fișier asigură consistența datelor persistente

### 2.5 Variabile Volatile

```java
private static volatile ServerSocket serverSocket;
private static volatile boolean serverRunning = true;
```

**Rol:** Asigură vizibilitate între thread-uri pentru:
- Flag-ul de shutdown accesibil din scheduler și main loop
- Referința ServerSocket accesibilă din lambda-ul de shutdown

---

## 3. Utilizarea Futures și Thread Pools

### 3.1 Configurația Thread Pools

Sistemul utilizează o **configurație adaptivă** bazată pe un procent din pool-ul total:

```java
private static final int TOTAL_T = Config.getAllocationPoolSize();  // ex: 8
private static final int WORKER_T = Math.max(1, (int) (TOTAL_T * 0.4));  // 40% pentru workers
private static final int READER_T = Math.max(1, TOTAL_T - WORKER_T);     // 60% pentru conexiuni
```

| Pool | Dimensiune | Rol |
|------|------------|-----|
| **connectionPool** | 60% din TOTAL_T | Gestionează conexiuni client (I/O bound) |
| **workerPool** | 40% din TOTAL_T | Procesează rezervări (CPU bound) |
| **auditScheduler** | 1 thread | Execută audit periodic și shutdown programat |

### 3.2 Pattern-ul Future pentru Rezervări

Rezervările sunt procesate **asincron** prin WorkerPool, folosind `Future<Response>`:

```java
private Response handleRequest(Request req) throws ExecutionException, InterruptedException {
    if (req.type == Request.Type.RESERVE) {
        // Submitere task către workerPool
        Future<Response> allocationFuture = workerPool.submit(() -> performReservation(req));
        // Blocare până la obținerea rezultatului
        return allocationFuture.get();
    } else if (req.type == Request.Type.CONFIRM) {
        // Confirmările se execută sincron în connectionPool
        return performConfirmation(req);
    }
    return new Response(false, "Unknown command", 0, 0);
}
```

**Avantaje:**
- **Separarea responsabilităților**: connectionPool citește cereri, workerPool procesează
- **Scalabilitate**: Rezervările CPU-intensive nu blochează citirea altor conexiuni
- **Control**: `Future.get()` permite așteptarea rezultatului înainte de răspuns

### 3.3 Scheduling Periodic - AuditTask

```java
ScheduledExecutorService auditScheduler = Executors.newSingleThreadScheduledExecutor();

// Audit periodic
auditScheduler.scheduleAtFixedRate(new AuditTask(), 
    Config.getAuditIntervalSec(),    // delay inițial
    Config.getAuditIntervalSec(),    // perioadă
    TimeUnit.SECONDS);

// Shutdown programat
auditScheduler.schedule(() -> {
    serverRunning = false;
    serverSocket.close();
    connectionPool.shutdown();
    workerPool.shutdown();
    // ...
}, Config.getServerRuntimeMinutes(), TimeUnit.MINUTES);
```

### 3.4 Graceful Shutdown

Secvența de shutdown asigură terminare corectă:

1. `serverRunning = false` → oprește acceptarea noilor cereri
2. `serverSocket.close()` → declanșează `SocketException` în main loop
3. `connectionPool.shutdown()` → nu mai acceptă task-uri noi
4. `awaitTermination(10, SECONDS)` → așteaptă finalizarea task-urilor active
5. `shutdownNow()` → forțează terminarea dacă timeout expiră

---

## 4. Analiza Performanței

### 4.1 Metrici Colectate (Client-side)

Clientul colectează statistici în timp real folosind variabile atomice:

```java
private static final AtomicLong totalLatency = new AtomicLong(0);
private static final AtomicLong reservationsLatency = new AtomicLong(0);
private static final AtomicLong confirmationsLatency = new AtomicLong(0);
private static final AtomicInteger reservations = new AtomicInteger(0);
private static final AtomicInteger confirmations = new AtomicInteger(0);
```

### 4.2 Indicatori de Performanță

| Metric | Formula | Interpretare |
|--------|---------|--------------|
| **Latență medie (ms)** | `totalLatency / totalRequests` | Timp mediu de răspuns server |
| **Throughput (req/s)** | `totalRequests / secondsRun` | Cereri procesate pe secundă |
| **Latență rezervare** | `reservationsLatency / reservations` | Timp mediu pentru RESERVE |
| **Latență confirmare** | `confirmationsLatency / confirmations` | Timp mediu pentru CONFIRM |

### 4.3 Rezultate Tipice

În condiții de testare (configurație default):

```
>>> STATS: Total=100 | AvgTotal=15.42 ms | ThrTotal=0.55 req/s
           RESERVE: count=50 | avg=18.24 ms | thr=0.28 req/s
           CONFIRM: count=50 | avg=12.60 ms | thr=0.27 req/s
```

**Observații:**
- Rezervările au latență mai mare datorită operației CAS și scrierii în fișier
- Confirmările sunt mai rapide (doar verificare și actualizare status)
- Throughput-ul este limitat de `Thread.sleep(3000)` în client (design deliberat)

### 4.4 Factori care Influențează Performanța

| Factor | Impact | Configurabil în |
|--------|--------|-----------------|
| Dimensiune thread pool | ↑ paralelism, ↑ throughput | `allocation.pool.size` |
| Număr depozite | ↑ distribuție load | `depot.count` |
| Timeout confirmare | ↑ → mai multe expirări | `timeout.sign.ms` |
| Interval audit | ↑ frecvență → ↑ overhead | `audit.interval.sec` |

### 4.5 Diagrama Fluxului de Cereri

```
Client               ConnectionPool          WorkerPool           Data Layer
   │                      │                      │                    │
   │───RESERVE Request───►│                      │                    │
   │                      │──submit(task)───────►│                    │
   │                      │                      │───CAS(inventory)──►│
   │                      │                      │◄──────success──────│
   │                      │                      │───saveOrder()─────►│
   │                      │◄─────Future.get()────│                    │
   │◄────Response─────────│                      │                    │
   │                      │                      │                    │
   │ (client thinks...)   │                      │                    │
   │                      │                      │                    │
   │───CONFIRM Request───►│                      │                    │
   │                      │──synchronized(order)─┼────────────────────│
   │                      │───saveContract()────►│                    │
   │◄────Response─────────│                      │                    │
```

---

## 5. Concluzii

### 5.1 Puncte Forte

- ✅ **Sincronizare eficientă**: CAS pentru inventar, lock-uri fine pentru comenzi
- ✅ **Separarea thread pools**: I/O-bound vs CPU-bound
- ✅ **Futures**: Procesare asincronă cu control asupra rezultatelor
- ✅ **Graceful shutdown**: Terminare corectă fără pierdere de date
- ✅ **Configurabilitate**: Parametri externalizați în config.properties

### 5.2 Îmbunătățiri Posibile

- Implementare **connection pooling** pentru clienți
- Adăugare **retry mechanism** pentru confirmare eșuată
- **Monitorizare avansată** cu metrici JMX sau Prometheus
- **Load balancing** între depozite

---

**Autor:** [Numele tău]  
**Data:** Ianuarie 2026
