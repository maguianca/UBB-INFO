package ro.ppd2025;
import java.util.LinkedList;
import java.util.Queue;

public class Coada {
    private final Queue<Pereche> coada = new LinkedList<>();
    private volatile boolean isFinished = false;

    public synchronized void put(Pereche p) {
        coada.offer(p);
        notifyAll();
    }

    public synchronized Pereche take() throws InterruptedException {
        while (coada.isEmpty()) {
            if (isFinished) {
                return null;
            }
            wait();
        }
        return coada.poll();
    }
    public synchronized void setFinished() {
        isFinished = true;
        notifyAll();
    }

    public synchronized boolean isEmpty() {
        return coada.isEmpty();
    }
}