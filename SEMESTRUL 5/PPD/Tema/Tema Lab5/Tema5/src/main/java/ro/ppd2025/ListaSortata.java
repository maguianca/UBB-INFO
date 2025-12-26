package ro.ppd2025;


public class ListaSortata {
    private final Node head;
    private final Node tail;

    public ListaSortata() {
        head = new Node(Integer.MIN_VALUE, 0);
        tail = new Node(Integer.MAX_VALUE, 0);
        head.next = tail;
    }

    public void insertByNotaDesc(int id, int nota) {
        Node pred = head; pred.lock.lock();
        Node curr = pred.next; curr.lock.lock();
        try {
            while (curr != tail && curr.nota >= nota) {
                pred.lock.unlock();
                pred = curr;
                curr = curr.next;
                curr.lock.lock();
            }
            Node n = new Node(id, nota);
            n.next = curr;
            pred.next = n;
        } finally {
            curr.lock.unlock();
            pred.lock.unlock();
        }
    }

    public void scrieInFisier(String numeFisier) {
        try (java.io.FileWriter w = new java.io.FileWriter(numeFisier)) {
            w.write("ID_Student,Nota_Finala\n");
            Node c = head.next;
            while (c != tail) {
                w.write(c.id + "," + c.nota + "\n");
                c = c.next;
            }
        } catch (Exception e) {
            System.err.println("Eroare la scriere: " + e.getMessage());
        }
    }
}
