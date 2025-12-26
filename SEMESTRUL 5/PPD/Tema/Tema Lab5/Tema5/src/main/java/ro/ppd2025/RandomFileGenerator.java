package ro.ppd2025;
import java.io.FileWriter;
import java.io.IOException;
import java.util.HashSet;
import java.util.Random;
import java.util.Set;

public class RandomFileGenerator {
    private static final int NUMAR_PROIECTE = 10;
    private static final int NUMAR_STUDENTI = 500;
    private static final int NOTA_MINIMA_PROIECT = 0;
    private static final int NOTA_MAXIMA_PROIECT = 10;
    private static final int MINIM_NOTE_PER_FISIER = 200;
    private static final int MAXIM_NOTE_PER_FISIER = 500;

    private static final Random RANDOM = new Random();

    public static void main(String[] args) {
        for (int i = 1; i <= NUMAR_PROIECTE; i++) {
            String numeFisier = "proiect" + i + ".txt";
            genereazaFisierProiect(numeFisier);
        }
        System.out.println("Generarea finalizata.");
    }

    private static void genereazaFisierProiect(String numeFisier) {
        int numarNoteDeGenerat = RANDOM.nextInt(MAXIM_NOTE_PER_FISIER - MINIM_NOTE_PER_FISIER + 1) + MINIM_NOTE_PER_FISIER;
        Set<Integer> studentiCuNota = new HashSet<>();
        try (FileWriter writer = new FileWriter(numeFisier)) {
            for (int k = 0; k < numarNoteDeGenerat; k++) {
                int idStudent;
                do {
                    idStudent = RANDOM.nextInt(NUMAR_STUDENTI) + 1001;
                } while (k < NUMAR_STUDENTI && studentiCuNota.contains(idStudent));
                studentiCuNota.add(idStudent);
                int nota = RANDOM.nextInt(NOTA_MAXIMA_PROIECT - NOTA_MINIMA_PROIECT + 1) + NOTA_MINIMA_PROIECT;
                if(nota==0)
                    nota=-1;
                writer.write(idStudent + "," + nota + "\n");
            }
            System.out.println("Fisier creat: " + numeFisier);

        } catch (IOException e) {
            System.err.println("Eroare la scrierea fisierului " + numeFisier + ": " + e.getMessage());
        }
    }
}