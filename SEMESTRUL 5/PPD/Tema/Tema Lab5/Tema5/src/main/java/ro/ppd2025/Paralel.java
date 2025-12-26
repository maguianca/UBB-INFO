
package ro.ppd2025;

import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.sql.*;
import java.util.*;
import java.util.concurrent.ConcurrentHashMap;
import java.util.concurrent.atomic.AtomicInteger;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

public class Paralel {

    private static final String[] NUME_TABELE = {
            "proiect1", "proiect2", "proiect3", "proiect4",
            "proiect5", "proiect6", "proiect7", "proiect8",
            "proiect9", "proiect10"
    };

    private static final String JDBC_URL = "jdbc:sqlite:identifier.sqlite";


    public static void proceseazaParalel(int p, int pr) {
        if (pr <= 0 || pr > p) {
            System.err.println("Eroare: Parametri invalizi");
            return;
        }
        int MAX_S = 100;
        Coada coada = new Coada(MAX_S);
        ListaInlantuita lista = new ListaInlantuita();

        int pw = p - pr;
        System.out.println("Total thread-uri (p): " + p);
        System.out.println("Thread-uri Reader (pr): " + pr);
        System.out.println("Thread-uri Worker (pw): " + pw);

        ExecutorService readers = Executors.newFixedThreadPool(pr);
        AtomicInteger tablesRemaining = new AtomicInteger(NUME_TABELE.length);

        for (String table : NUME_TABELE) {
            readers.submit(() -> {
                try (Connection conn = DriverManager.getConnection(JDBC_URL)) {
                    try (Statement pragma = conn.createStatement()) {
                        pragma.execute("PRAGMA journal_mode=WAL;");
                        pragma.execute("PRAGMA synchronous=NORMAL;");
                    } catch (SQLException ignore) {
                    }
                    new ReaderDbTask(conn, table, coada).run();
                } catch (SQLException e) {
                    System.err.println("Eroare conexiune SQLite pentru tabelul " + table + ": " + e.getMessage());
                } finally {
                    if (tablesRemaining.decrementAndGet() == 0) {
                        coada.setFinished();
                    }
                }
            });
        }
        readers.shutdown();
        Set<Integer> copiat = Collections.newSetFromMap(new ConcurrentHashMap<Integer, Boolean>());
        Thread[] workersInsert = new Thread[pw];
        for (int i = 0; i < pw; i++) {
            workersInsert[i] = new WorkerThread(coada, lista, copiat);
            workersInsert[i].start();
        }
        for (Thread t : workersInsert) {
            try {
                t.join();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
        ListaSortata sorted = new ListaSortata();
        CoadaSortata coadaS = new CoadaSortata();

        Node cur = lista.first();
        Node tail = lista.tailSentinel();
        while (cur != tail) {
            if (!copiat.contains(cur.id)) {
                coadaS.offer(new Pereche(cur.id, cur.nota));
            }
            cur = cur.next;
        }
        coadaS.setFinished();

        Thread[] workersSort = new Thread[pw];
        for (int i = 0; i < pw; i++) {
            workersSort[i] = new WorkerSort(coadaS, sorted);
            workersSort[i].start();
        }
        for (Thread t : workersSort) {
            try {
                t.join();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }

        String out = "rezultate_paralel_db.txt";
        sorted.scrieInFisier(out);
        System.out.println("Scris: " + out);
    }

    public static boolean comparaRezultate(String fisier1, String fisier2) throws IOException {
        Map<Integer, Integer> map1 = citesteFisier(fisier1);
        Map<Integer, Integer> map2 = citesteFisier(fisier2);
        return map1.equals(map2);
    }

    private static Map<Integer, Integer> citesteFisier(String fisier) throws IOException {
        Map<Integer, Integer> map = new HashMap<>();
        try (BufferedReader br = new BufferedReader(new FileReader(fisier))) {
            String line;
            br.readLine();
            while ((line = br.readLine()) != null) {
                String[] parts = line.split(",");
                int id = Integer.parseInt(parts[0].trim());
                int nota = Integer.parseInt(parts[1].trim());
                map.put(id, nota);
            }
        }
        return map;
    }

    public static void main_paralel(int p, int pr) throws IOException {
        proceseazaParalel(p, pr);
        if (comparaRezultate("rezultate_secvential_db.txt", "rezultate_paralel_db.txt") && comparaRezultate("rezultate_paralel.txt", "rezultate_paralel_db.txt")) {
                System.out.println("Fisierele coincid");
        } else {
            System.out.println("Fisierele nu coincid");
        }
    }
}
