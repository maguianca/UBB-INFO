
package ro.ppd2025;

import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.locks.Condition;
import java.util.concurrent.locks.ReentrantLock;

public class Coada {
    private final List<Pereche> buf;
    private final int capacity;
    private final ReentrantLock lock = new ReentrantLock();
    private final Condition notEmpty = lock.newCondition();
    private final Condition notFull  = lock.newCondition();
    private boolean isFinished = false;

    public Coada(int capacity) {
        this.capacity = capacity;
        this.buf = new ArrayList<>(capacity);
    }

    public void put(Pereche p) throws InterruptedException {
        lock.lock();
        try {
            while (buf.size() == capacity) {
                notFull.await();
            }
            buf.add(p);
            notEmpty.signal();
        } finally {
            lock.unlock();
        }
    }

    public Pereche take() throws InterruptedException {
        lock.lock();
        try {
            while (buf.isEmpty()) {
                if (isFinished) return null;
                notEmpty.await();
            }
            Pereche p = buf.remove(0);
            notFull.signal();
            return p;
        } finally {
            lock.unlock();
        }
    }

    public void setFinished() {
        lock.lock();
        try {
            isFinished = true;
            notEmpty.signalAll();
        } finally {
            lock.unlock();
        }
    }
}
