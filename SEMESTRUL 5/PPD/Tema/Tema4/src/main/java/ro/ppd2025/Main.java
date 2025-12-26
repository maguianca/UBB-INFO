
package ro.ppd2025;

public class Main {
    public static void main(String[] args) throws Exception {
        if (args.length == 0) {
            System.err.println("Usage: sequential | parallel <readerThreads> <writerThreads>");
            return;
        }

        String type = args[0];

        long start = System.nanoTime();

        if (type.equalsIgnoreCase("sequential")) {
            Secvential.main_secvential();
        } else if (type.equalsIgnoreCase("parallel")) {
            if (args.length < 3) {
                System.err.println("Usage: parallel <readerThreads> <writerThreads>");
                return;
            }
            int p = Integer.parseInt(args[1]);
            int pr = Integer.parseInt(args[2]);
            Paralel.main_paralel(p, pr);
        } else {
            System.err.println("Invalid type: " + type);
            return;
        }

        long end = System.nanoTime();

        double timeMs = (end - start) / 1_000_000.0;
        System.out.println(timeMs);

    }
}
