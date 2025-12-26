package ro.ppd2025;
import java.io.*;
import java.util.Scanner;
import ro.ppd2025.Node;

class ListaInlantuita {
    private Node head;

    public synchronized void adaugaSauActualizeaza(int id, int nota) {
        Node current = head;
        Node prev = null;

        while (current != null) {
            if (current.id == id) {
                current.nota += nota;
                return;
            }
            prev = current;
            current = current.next;
        }

        Node nou = new Node(id, nota);
        if (prev == null) {
            head = nou;
        } else {
            prev.next = nou;
        }
    }
    public synchronized void scrieInFisier(String numeFisier) {
        try (FileWriter writer = new FileWriter(numeFisier)) {
            writer.write("ID_Student,Nota_Finala\n");
            Node current = head;
            while (current != null) {
                writer.write(current.id + "," + current.nota + "\n");
                current = current.next;
            }
        } catch (IOException e) {
            System.err.println("Eroare la scriere: " + e.getMessage());
        }
    }
}
