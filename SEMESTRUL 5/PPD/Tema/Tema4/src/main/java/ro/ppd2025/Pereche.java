package ro.ppd2025;
import java.util.HashMap;
import java.util.Map;

public class Pereche {
    public final int id;
    public final int nota;

    public Pereche(int id, int nota) {
        this.id = id;
        this.nota = nota;
    }
    int getId() {
        return id;
    }
    int getNota() {
        return nota;
    }
}
