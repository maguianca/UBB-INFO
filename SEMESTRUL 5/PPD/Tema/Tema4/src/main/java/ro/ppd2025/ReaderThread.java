package ro.ppd2025;

import java.io.File;
import java.io.IOException;
import java.util.Scanner;

import java.util.concurrent.atomic.AtomicInteger;

public class ReaderThread extends Thread {
    private final String[] fisiere;
    private final AtomicInteger indexCurent;
    private final Coada coada;

    public ReaderThread(String[] fisiere, AtomicInteger indexCurent, Coada coada) {
        this.fisiere = fisiere;
        this.indexCurent = indexCurent;
        this.coada = coada;
    }

    @Override
    public void run() {
        while (true) {
            int i = indexCurent.getAndIncrement();
            if (i >= fisiere.length) {
                break;
            }
            String numeFisier = fisiere[i];
            citesteFisier(numeFisier);
        }
    }

    private void citesteFisier(String numeFisier) {
        try (java.io.BufferedReader br = new java.io.BufferedReader(
                new java.io.FileReader(numeFisier))) {

            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty()) continue;
                String[] parts = line.split("[,\\s]+");
                int id = Integer.parseInt(parts[0]);
                int nota = Integer.parseInt(parts[1]);
                coada.put(new Pereche(id, nota));
            }
        } catch (Exception e) {
            System.err.println("Eroare" + numeFisier + ": " + e.getMessage());
        }
    }
}
