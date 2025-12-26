
package ro.ppd2025;

class WorkerThread extends Thread {
    private final Coada coada;
    private final ListaInlantuita listaRezultate;
    private final java.util.Set<Integer> copiat;

    public WorkerThread(Coada coada, ListaInlantuita listaRezultate, java.util.Set<Integer> copiat) {
        this.coada = coada;
        this.listaRezultate = listaRezultate;
        this.copiat = copiat;
    }

    @Override
    public void run() {
        try {
            while (true) {
                Pereche p = coada.take();
                if (p == null) break;

                int id = p.getId();
                int nota = p.getNota();

                if (nota == -1) {
                    copiat.add(id);
                    listaRezultate.delete(id);
                } else {
                    if (!copiat.contains(id)) {
                        listaRezultate.adaugaSauActualizeaza(id, nota);
                    }
                }
            }
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
        }
    }
}
