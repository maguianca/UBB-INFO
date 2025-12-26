package ro.ppd2025;
import java.io.BufferedReader;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.util.Arrays;
import java.util.HashMap;
import java.util.Map;
import java.util.concurrent.atomic.AtomicInteger;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.nio.file.Files;
public class Paralel {
    private static final String[] NUME_FISIERE = {
            "proiect1.txt", "proiect2.txt", "proiect3.txt", "proiect4.txt",
            "proiect5.txt", "proiect6.txt", "proiect7.txt", "proiect8.txt",
            "proiect9.txt", "proiect10.txt"
    };

    public static void proceseazaParalel(int p, int pr) {
        if (pr <= 0 || pr > p) {
            System.err.println("Eroare: Parametri invalizi");
            return;
        }

        Coada coada = new Coada();
        ListaInlantuita lista = new ListaInlantuita();

        int pw = p - pr;
        System.out.println("Total thread-uri (p): " + p);
        System.out.println("Thread-uri Reader (pr): " + pr);
        System.out.println("Thread-uri Worker (pw): " + pw);

        //long startTime = System.nanoTime();
        AtomicInteger indexFisier = new AtomicInteger(0);
        Thread[] readerThreads = new Thread[pr];
        for (int i = 0; i < pr; i++) {
            readerThreads[i] = new ReaderThread(NUME_FISIERE, indexFisier, coada);
            readerThreads[i].start();
        }
        Thread[] workerThreads = new Thread[pw];
        for (int i = 0; i < pw; i++) {
            workerThreads[i] = new WorkerThread(coada, lista);
            workerThreads[i].start();
        }
        for (Thread t : readerThreads) {
            try {
                t.join();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }
        coada.setFinished();
        for (Thread t : workerThreads) {
            try {
                t.join();
            } catch (InterruptedException e) {
                Thread.currentThread().interrupt();
            }
        }

        lista.scrieInFisier("rezultate_paralel.txt");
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

    public static void main_paralel(int p, int pr) throws IOException{
        proceseazaParalel(p,pr);
        if(comparaRezultate("rezultate_secvential.txt", "rezultate_paralel.txt")){
            System.out.println("Fisierele coincid");
        } else {
            System.out.println("Fisierele nu coincid");
        }
    }
}
