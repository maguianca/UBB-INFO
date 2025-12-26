package ro.ppd2025;

public class WorkerSort extends Thread {
    private final CoadaSortata coada;
    private final ListaSortata sorted;

    public WorkerSort(CoadaSortata coada, ListaSortata sorted) {
        this.coada = coada;
        this.sorted = sorted;
    }

    @Override
    public void run() {
        try {
            while (true) {
                Pereche p = coada.poll();
                if (p == null) break;
                sorted.insertByNotaDesc(p.getId(), p.getNota());
            }
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
    }
}
