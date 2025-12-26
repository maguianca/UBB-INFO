
package ro.ppd2025;

import java.io.*;
import java.sql.Connection;
import java.sql.DriverManager;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.util.*;
import ro.ppd2025.ListaInlantuita;
import java.sql.Connection;
import java.sql.Statement;
import java.sql.ResultSet;
import java.sql.SQLException;

public class Secvential {
    private static ListaInlantuita listaInlantuita = new ListaInlantuita();
    private static final Set<Integer> copiat = new HashSet<>();
    private static final String[] NUME_TABELE = {
            "proiect1", "proiect2", "proiect3", "proiect4",
            "proiect5", "proiect6", "proiect7", "proiect8",
            "proiect9", "proiect10"
    };
    private static final String JDBC_URL = "jdbc:sqlite:identifier.sqlite"; ;

    public static void main_secvential() {
        try (Connection conn = DriverManager.getConnection(JDBC_URL)) {
            for (String numeTabel : NUME_TABELE) {
                procesareTabel(conn, numeTabel);
            }
        } catch (SQLException e) {
            System.err.println("Eroare de conexiune SQLite: " + e.getMessage());
            return;
        }
        listaInlantuita.scrieInFisier("rezultate_secvential_db.txt");
        System.out.println("Rezultate salvate.");
    }

    private static void procesareTabel(Connection conn, String numeTabel) {
        System.out.println("Procesare tabel: " + numeTabel);
        final String sql = "SELECT id, nota FROM " + numeTabel;
        try (Statement st = conn.createStatement();
             ResultSet rs = st.executeQuery(sql)) {

            while (rs.next()) {
                int idStudent = rs.getInt("id");
                int notaProiect = rs.getInt("nota");

                if (notaProiect == -1) {
                    copiat.add(idStudent);
                    listaInlantuita.delete(idStudent);
                } else {
                    if (!copiat.contains(idStudent)) {
                        listaInlantuita.adaugaSauActualizeaza(idStudent, notaProiect);
                    }
                }
            }
        } catch (SQLException e) {
            System.err.println("Eroare la citirea tabelului " + numeTabel + ": " + e.getMessage());
        }
    }

    private static void procesare(String numeFisier) {
        System.out.println("Procesare: " + numeFisier);
        try (BufferedReader br = new BufferedReader(new FileReader(numeFisier))) {
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty()) continue;
                if (line.startsWith("ID")) continue;
                String[] parts = line.split("[,\\s]+");
                if (parts.length < 2) {
                    System.err.println("Linie invalidă în " + numeFisier + ": " + line);
                    continue;
                }

                try {
                    int idStudent = Integer.parseInt(parts[0]);
                    int notaProiect = Integer.parseInt(parts[1]);

                    if (notaProiect == -1) {
                        copiat.add(idStudent);
                        listaInlantuita.delete(idStudent);
                    } else {
                        if (!copiat.contains(idStudent)) {
                            listaInlantuita.adaugaSauActualizeaza(idStudent, notaProiect);
                        }
                    }
                } catch (NumberFormatException e) {
                    System.err.println("Eroare parse în " + numeFisier + ": " + line);
                }
            }
        } catch (IOException e) {
            System.err.println("Eroare la citire " + numeFisier + ": " + e.getMessage());
        }
    }

}
