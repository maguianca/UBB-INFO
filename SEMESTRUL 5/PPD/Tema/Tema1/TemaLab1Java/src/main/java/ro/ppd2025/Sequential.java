package ro.ppd2025;

import java.io.FileWriter;
import java.io.IOException;

public class Sequential {
    private final int N, M, n;
    private final int[][] matrix;
    private final int[][] convMatrix;
    private final String filename;

    public Sequential(int N, int M, int n, int[][] matrix, int[][] convMatrix, String filename) {
        this.N = N;
        this.M = M;
        this.n = n;
        this.matrix = matrix;
        this.convMatrix = convMatrix;
        this.filename = filename;
    }

    public int[][] compute() {
        int[][] resultMatrix = new int[N][M];
        final int w = n / 2;
        final int rMax = N - 1;
        final int cMax = M - 1;

        for (int row = 0; row < N; row++) {
            for (int col = 0; col < M; col++) {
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
        return resultMatrix;
    }

    public void writeToFile(int[][] resultMatrix) {
        try (FileWriter writer = new FileWriter(filename)) {
            writer.write("\nFinal Result is "+ resultMatrix[N/2][M/2]+ "\n");
            for (int[] row : resultMatrix) {
                for (int value : row) {
                    writer.write(value + " ");
                }
                writer.write("\n");
            }
        } catch (IOException e) {
            System.out.println("An error occurred while writing to the file.");
            e.printStackTrace();
        }
    }

    public int[][] run() {
        long startTime = System.nanoTime();
        int[][] resultMatrix = compute();
        writeToFile(resultMatrix);
        long endTime = System.nanoTime();
        System.out.println("\nSecvential: " + (endTime - startTime) + " ns");
        return resultMatrix;
    }
}
