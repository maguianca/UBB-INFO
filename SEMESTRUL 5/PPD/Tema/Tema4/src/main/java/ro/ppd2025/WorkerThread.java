package ro.ppd2025;

class WorkerThread extends Thread {
    private final Coada coada;
    private final ListaInlantuita listaRezultate;

    public WorkerThread(Coada coada, ListaInlantuita listaRezultate) {
        this.coada = coada;
        this.listaRezultate = listaRezultate;
    }

    @Override
    public void run() {
        try {
            while (true) {
                Pereche p = coada.take();
                if (p == null) {
                    break;
                }
                int id=p.getId();
                int nota=p.getNota();
                listaRezultate.adaugaSauActualizeaza(id, nota);
            }
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
    }
}