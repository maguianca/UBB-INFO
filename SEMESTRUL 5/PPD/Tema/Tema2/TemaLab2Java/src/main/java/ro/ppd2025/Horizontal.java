package ro.ppd2025;

import java.io.FileWriter;
import java.io.IOException;
import java.util.concurrent.CyclicBarrier;

public class Horizontal {
    private final int N, M, n, p;
    private final int[][] matrix;
    private final int[][] convMatrix;
    private final String filename;
    private CyclicBarrier barrier;

    public Horizontal(int N, int M, int n, int p, int[][] matrix, int[][] convMatrix, String filename) {
        this.N = N;
        this.M = M;
        this.n = n;
        this.p = p;
        this.matrix = matrix;
        this.convMatrix = convMatrix;
        this.filename = filename;
    }

    public int[][] run() throws InterruptedException {
        long startTime = System.nanoTime();

        int threadsCount = Math.min(p, N);
        Thread[] threads = new Thread[threadsCount];
        barrier = new CyclicBarrier(threadsCount);
        int rowsPerThread = N / threadsCount;
        int extra = N % threadsCount;
        int startRow = 0;

        for (int i = 0; i < threadsCount; i++) {
            int endRow = startRow + rowsPerThread + (i < extra ? 1 : 0);
            threads[i] = new HorizontalThread(startRow, endRow, barrier);
            threads[i].start();
            startRow = endRow;
        }

        for (Thread thread : threads) {
            thread.join();
        }

        long endTime = System.nanoTime();
        System.out.println("\nHorizontal: " + (endTime - startTime) + " ns");
        writeToFile();
        return matrix;
    }

    private void writeToFile() {
        try (FileWriter writer = new FileWriter(filename)) {
            writer.write("\nFinal Result is " + matrix[N / 2][M / 2] + "\n");
            for (int[] row : matrix) {
                for (int val : row) {
                    writer.write(val + " ");
                }
                writer.write("\n");
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }

    private class HorizontalThread extends Thread {
        private final int start, end;
        private final CyclicBarrier barrier;

        public HorizontalThread(int start, int end, CyclicBarrier barrier) {
            this.start = start;
            this.end = end;
            this.barrier = barrier;
        }

        @Override
        public void run() {
                try {
                    int[] margin_top = new int[M];
                    int[] margin_buttom = new int[M];
                    int index_start=start > 0 ? start - 1 : start;
                    int index_end=(end < N) ? end : (N - 1);
                    System.arraycopy(matrix[index_start], 0, margin_top,   0, M);
                    System.arraycopy(matrix[index_end],     0, margin_buttom, 0, M);
                    barrier.await();

                    int[] line_prev = new int[M];
                    int[] line_current = new int[M];
                    int[] line_next = new int[M];
                    int[] computed  = new int[M];

                    System.arraycopy(margin_top, 0, line_prev, 0, M);
                    System.arraycopy(matrix[start], 0, line_current, 0, M);
                    if (start + 1 < end) {
                        System.arraycopy(matrix[start + 1], 0, line_next, 0, M);
                    } else {
                        System.arraycopy(margin_buttom, 0, line_next, 0, M);
                    }
                    for (int row = start; row < end; row++) {
                        for (int col = 0; col < M; col++) {
                            int colLeft = (col > 0) ? col - 1 : 0;
                            int colRight = (col + 1 < M) ? col + 1 : M - 1;

                            int sum =
                                    line_prev[colLeft] * convMatrix[0][0] + line_prev[col] * convMatrix[0][1] + line_prev[colRight] * convMatrix[0][2] +
                                            line_current[colLeft] * convMatrix[1][0] + line_current[col] * convMatrix[1][1] + line_current[colRight] * convMatrix[1][2] +
                                            line_next[colLeft] * convMatrix[2][0] + line_next[col] * convMatrix[2][1] + line_next[colRight] * convMatrix[2][2];

                            computed[col] = sum;
                        }

                        System.arraycopy(computed, 0, matrix[row], 0, M);
                        if (row + 1 < end) {
                            int[] dummy = line_prev;
                            line_prev = line_current;
                            line_current = line_next;
                            line_next = dummy;//pointeaza spre nimic pentru a nu suprascrie linia_curent
                            if (row + 2 < end) {
                                System.arraycopy(matrix[row + 2], 0, line_next, 0, M);
                            } else {
                                System.arraycopy(margin_buttom, 0, line_next, 0, M);
                            }
                        }
                    }
                } catch (Exception e) {
                    e.printStackTrace();
                }

        }
    }
}

