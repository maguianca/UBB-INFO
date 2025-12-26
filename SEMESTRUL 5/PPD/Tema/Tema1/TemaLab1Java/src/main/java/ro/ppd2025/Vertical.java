package ro.ppd2025;

import java.io.FileWriter;
import java.io.IOException;

public class Vertical {
    private final int N, M, n, p;
    private final int[][] matrix;
    private final int[][] convMatrix;
    private final String filename;
    private final int[][] resultMatrix;

    public Vertical(int N, int M, int n, int p, int[][] matrix, int[][] convMatrix, String filename) {
        this.N = N;
        this.M = M;
        this.n = n;
        this.p = p;
        this.matrix = matrix;
        this.convMatrix = convMatrix;
        this.filename = filename;
        this.resultMatrix = new int[N][M];
    }

    public int[][] run() throws InterruptedException {
        long startTime = System.nanoTime();
        int threadsCount = Math.min(p, M);
        Thread[] threads = new Thread[threadsCount];

        int colsPerThread = M / threadsCount;
        int extra = M % threadsCount;
        int startCol = 0;

        for (int i = 0; i < threadsCount; i++) {
            int endCol = startCol + colsPerThread + (i < extra ? 1 : 0);
            threads[i] = new VerticalThread(startCol, endCol);
            threads[i].start();
            startCol = endCol;
        }

        for (Thread thread : threads) {
            thread.join();
        }

        long endTime = System.nanoTime();
        System.out.println("\nVertical: " + (endTime - startTime) + " ns");
        writeToFile();
        return resultMatrix;
    }

    private void writeToFile() {
        try (FileWriter writer = new FileWriter(filename)) {
            writer.write("\nFinal Result is " + resultMatrix[N/2][M/2] + "\n");
            for (int[] row : resultMatrix) {
                for (int val : row) {
                    writer.write(val + " ");
                }
                writer.write("\n");
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    private class VerticalThread extends Thread {
        private final int startCol, endCol;
        public VerticalThread(int startCol, int endCol) {
            this.startCol = startCol;
            this.endCol = endCol;
        }
        @Override
        public void run() {
            final int w = n / 2;
            final int rMax = N - 1;
            final int cMax = M - 1;
            for (int row = 0; row < N; row++) {
                for (int col = startCol; col < endCol; col++) {
                    int sum = 0;
                    for (int ki = -w; ki <= w; ki++) {
                        for (int kj = -w; kj <= w; kj++) {
                            int r = row + ki;
                            int c = col + kj;
                            // CLAMP
                            if (r < 0) r = 0;
                            else if (r > rMax) r = rMax;
                            if (c < 0) c = 0;
                            else if (c > cMax) c = cMax;

                            sum += matrix[r][c] * convMatrix[ki + w][kj + w];
                        }
                    }
                    resultMatrix[row][col] = sum;
                }
            }
        }
    }
}
