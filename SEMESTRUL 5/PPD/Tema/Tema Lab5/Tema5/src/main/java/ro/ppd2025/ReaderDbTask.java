package ro.ppd2025;
import java.sql.Connection;
import java.sql.ResultSet;
import java.sql.SQLException;
import java.sql.Statement;

public class ReaderDbTask implements Runnable {
    private final Connection conn;
    private final String tableName;
    private final Coada coada;

    public ReaderDbTask(Connection conn, String tableName, Coada coada) {
        this.conn = conn;
        this.tableName = tableName;
        this.coada = coada;
    }

    @Override
    public void run() {
        final String sql = "SELECT id, nota FROM " + tableName;
        System.out.println("Reader DB: " + tableName);

        try (Statement st = conn.createStatement();
             ResultSet rs = st.executeQuery(sql)) {

            while (rs.next()) {
                int id = rs.getInt("id");
                int nota = rs.getInt("nota");

                coada.put(new Pereche(id, nota));
            }

        } catch (SQLException e) {
            System.err.println("Eroare citire tabel " + tableName + ": " + e.getMessage());
        } catch (InterruptedException ie) {
            Thread.currentThread().interrupt();
            System.err.println("Reader DB întrerupt pe " + tableName);
        }
    }
}
