package ro.ppd2025;

import java.io.FileWriter;
import java.io.IOException;

public class Delta {
    int N, M, n, p;
    int[][] matrix;
    int[][] convMatrix;
    int[][] resultMatrix;
    String filename;

    public Delta(int N, int M, int n, int p, int[][] matrix, int[][] convMatrix, String filename) {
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
        int threadsCount = Math.max(1, p);
        resultMatrix = new int[N][M];

        Thread[] threads = new Thread[threadsCount];
        for (int t = 0; t < threadsCount; t++) {
            threads[t] = new DeltaThread(t, threadsCount);
            threads[t].start();
        }
        for (int t = 0; t < threadsCount; t++) {
            threads[t].join();
        }

        long endTime = System.nanoTime();
        System.out.println("\nDelta: " + (endTime - startTime) + " ns");
        writeToFile(resultMatrix, filename);
        return resultMatrix;
    }

    private void writeToFile(int[][] resultMatrix, String filename) {
        try (FileWriter writer = new FileWriter(filename)) {
            writer.write("\nFinal Result is " + resultMatrix[N/2][M/2] + "\n");
            for (int[] row : resultMatrix) {
                for (int value : row) writer.write(value + " ");
                writer.write("\n");
            }
        } catch (IOException e) {
            System.out.println("An error occurred while writing to the file.");
            e.printStackTrace();
        }
    }

    class DeltaThread extends Thread {
        private final int threadId;
        private final int threadsCount;

        public DeltaThread(int threadId, int threadsCount) {
            this.threadId = threadId;
            this.threadsCount = threadsCount;
        }

        @Override
        public void run() {
            final int w = n / 2;
            final int rMax = N - 1;
            final int cMax = M - 1;
            for (int idx = threadId; idx < N * M; idx += threadsCount) {
                int row = idx / M;
                int col = idx % M;
                int sum = 0;
                for (int ki = -w; ki <= w; ki++) {
                    int r = row + ki;
                    if (r < 0) r = 0; else if (r > rMax) r = rMax;
                    for (int kj = -w; kj <= w; kj++) {
                        int c = col + kj;
                        if (c < 0) c = 0; else if (c > cMax) c = cMax;
                        sum += matrix[r][c] * convMatrix[ki + w][kj + w];
                    }
                }
                resultMatrix[row][col] = sum;
            }
        }
    }
}
