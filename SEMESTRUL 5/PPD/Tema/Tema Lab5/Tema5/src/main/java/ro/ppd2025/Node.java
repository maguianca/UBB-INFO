package ro.ppd2025;


import java.util.concurrent.locks.ReentrantLock;

public class Node {
    public int id;
    public int nota;
    public Node next;
    public final ReentrantLock lock = new ReentrantLock();

    public Node() {}
    public Node(int id, int nota) {
        this.id = id;
        this.nota = nota;
    }
}
