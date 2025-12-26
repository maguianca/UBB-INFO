package ro.ppd2025;

import java.util.ArrayDeque;
import java.util.Queue;
import java.util.concurrent.locks.Condition;
import java.util.concurrent.locks.ReentrantLock;

public class CoadaSortata {
    private final Queue<Pereche> q = new ArrayDeque<>();
    private final ReentrantLock lock = new ReentrantLock();
    private final Condition notEmpty = lock.newCondition();
    private boolean isFinished = false;

    public void offer(Pereche p) {
        lock.lock();
        try {
            q.offer(p);
            notEmpty.signal();
        } finally {
            lock.unlock();
        }
    }

    public Pereche poll() throws InterruptedException {
        lock.lock();
        try {
            while (q.isEmpty() && !isFinished) {
                notEmpty.await();
            }
            if (q.isEmpty() && isFinished) return null;
            return q.poll();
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
