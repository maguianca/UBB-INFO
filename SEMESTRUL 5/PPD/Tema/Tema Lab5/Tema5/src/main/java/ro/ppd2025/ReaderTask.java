package ro.ppd2025;

import java.io.BufferedReader;
import java.io.FileReader;

public class ReaderTask implements Runnable {
    private final String numeFisier;
    private final Coada coada;

    public ReaderTask(String numeFisier, Coada coada) {
        this.numeFisier = numeFisier;
        this.coada = coada;
    }

    @Override
    public void run() {
        try (BufferedReader br = new BufferedReader(new FileReader(numeFisier))) {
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
            System.err.println("Eroare " + numeFisier + ": " + e.getMessage());
        }
    }
}
