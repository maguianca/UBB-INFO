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

    public void compute() {
        int[] line_prev = new int[M];
        int[] line_current = new int[M];
        int[] line_next = new int[M];

        System.arraycopy(matrix[0], 0, line_prev, 0, M);
        for (int row = 0; row < N; row++) {
            System.arraycopy(matrix[row], 0, line_current, 0, M);

            int index_next = (row + 1 < N) ? (row + 1) : (N - 1);
            System.arraycopy(matrix[index_next], 0, line_next, 0, M);

            for (int col = 0; col < M; col++) {
                int colLeft = (col > 0) ? col - 1 : 0;
                int colRight = (col + 1 < M) ? col + 1 : M - 1;

                int sum =
                        line_prev[colLeft] * convMatrix[0][0] + line_prev[col] * convMatrix[0][1] + line_prev[colRight] * convMatrix[0][2] +
                                line_current[colLeft] * convMatrix[1][0] +line_current[col] * convMatrix[1][1] + line_current[colRight] * convMatrix[1][2] +
                                line_next[colLeft] * convMatrix[2][0] + line_next[col] * convMatrix[2][1] + line_next[colRight] * convMatrix[2][2];

                matrix[row][col] = sum;
            }
            System.arraycopy(line_current, 0, line_prev, 0, M);
        }
    }

    public void writeToFile() {
        try (FileWriter writer = new FileWriter(filename)) {
            writer.write("\nFinal Result is " + matrix[N/2][M/2] + "\n");
            for (int[] row : matrix) {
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
        compute();
        writeToFile();
        long endTime = System.nanoTime();
        System.out.println("\nSecvential: " + (endTime - startTime) + " ns");
        return matrix;
    }
}
