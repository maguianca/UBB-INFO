package ro.ppd2025;

class Node {
    int id;
    int nota;
    Node next;

    Node(int id, int nota) {
        this.id = id;
        this.nota = nota;
        this.next = null;
    }
}
