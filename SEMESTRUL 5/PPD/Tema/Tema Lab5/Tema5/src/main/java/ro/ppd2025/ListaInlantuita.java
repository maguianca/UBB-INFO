
// src/ro/ppd2025/ListaInlantuita.java
package ro.ppd2025;

import java.io.FileWriter;
import java.io.IOException;

public class ListaInlantuita {
    private final Node head;
    private final Node tail;

    public ListaInlantuita() {
        head = new Node(Integer.MIN_VALUE, 0);
        tail = new Node(Integer.MAX_VALUE, 0);
        head.next = tail;
    }

    public void adaugaSauActualizeaza(int id, int nota) {
        Node pred = head;
        pred.lock.lock();
        Node curr = pred.next;
        curr.lock.lock();
        try {
            while (curr.id < id) {
                pred.lock.unlock();
                pred = curr;
                curr = curr.next;
                curr.lock.lock();
            }
            if (curr.id == id) {
                curr.nota += nota;
            } else {
                Node nou = new Node(id, nota);
                nou.next = curr;
                pred.next = nou;
            }
        } finally {
            curr.lock.unlock();
            pred.lock.unlock();
        }
    }

    public Integer get(int id) {
        Node pred = head; pred.lock.lock();
        Node curr = pred.next; curr.lock.lock();
        try {
            while (curr.id < id) {
                pred.lock.unlock();
                pred = curr;
                curr = curr.next;
                curr.lock.lock();
            }
            if (curr.id == id) return curr.nota;
            return null;
        } finally {
            curr.lock.unlock();
            pred.lock.unlock();
        }
    }

    public boolean set(int id, int notaNoua) {
        Node pred = head; pred.lock.lock();
        Node curr = pred.next; curr.lock.lock();
        try {
            while (curr.id < id) {
                pred.lock.unlock();
                pred = curr;
                curr = curr.next;
                curr.lock.lock();
            }
            if (curr.id == id) {
                curr.nota = notaNoua;
                return true;
            }
            return false;
        } finally {
            curr.lock.unlock();
            pred.lock.unlock();
        }
    }

    public boolean delete(int id) {
        Node pred = head; pred.lock.lock();
        Node curr = pred.next; curr.lock.lock();
        try {
            while (curr.id < id) {
                pred.lock.unlock();
                pred = curr;
                curr = curr.next;
                curr.lock.lock();
            }
            if (curr.id == id) {
                pred.next = curr.next;
                return true;
            }
            return false;
        } finally {
            curr.lock.unlock();
            pred.lock.unlock();
        }
    }

    public Node first() { return head.next; }
    public Node tailSentinel() { return tail; }


    public void scrieInFisier(String numeFisier) {
        try (FileWriter writer = new FileWriter(numeFisier)) {
            writer.write("ID_Student,Nota_Finala\n");
            Node current = head.next;
            while (current != tail) {
                writer.write(current.id + "," + current.nota + "\n");
                current = current.next;
            }
        } catch (IOException e) {
            System.err.println("Eroare la scriere: " + e.getMessage());
        }
    }
}
