package ro.ppd2025;
import java.io.File;
import java.io.FileWriter;
import java.io.IOException;
import java.util.HashMap;
import java.util.Map;
import java.util.Scanner;
import ro.ppd2025.ListaInlantuita;
public class Secvential {
    private static ListaInlantuita listaInlantuita = new ListaInlantuita();
    private static final String[] NUME_FISIERE = {
            "proiect1.txt", "proiect2.txt", "proiect3.txt", "proiect4.txt",
            "proiect5.txt", "proiect6.txt", "proiect7.txt", "proiect8.txt",
            "proiect9.txt", "proiect10.txt"
    };
    public static void main_secvential() {
        for (String numeFisier : NUME_FISIERE) {
            procesare(numeFisier);
        }
        listaInlantuita.scrieInFisier("rezultate_secvential.txt");
        System.out.println("Rezultate salvate.");
    }
    private static void procesare(String numeFisier) {
        System.out.println("Procesare: " + numeFisier);
        try (Scanner scanner = new Scanner(new File(numeFisier))) {
            while (scanner.hasNextLine()) {
                String linie = scanner.nextLine();
                String[] parti = linie.split(",");
                if (parti.length == 2) {
                    try {
                        int idStudent = Integer.parseInt(parti[0].trim());
                        int notaProiect = Integer.parseInt(parti[1].trim());
                        listaInlantuita.adaugaSauActualizeaza(idStudent, notaProiect);
                    } catch (NumberFormatException e) {
                        System.err.println("Eroare:" + numeFisier + ": " + linie);
                    }
                }
            }
        } catch (IOException e) {
            System.err.println("Eroare: " + numeFisier + ": " + e.getMessage());
        }
    }
}