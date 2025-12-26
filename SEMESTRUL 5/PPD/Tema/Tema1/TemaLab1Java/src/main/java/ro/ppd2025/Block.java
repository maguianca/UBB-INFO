package ro.ppd2025;

import java.io.FileWriter;
import java.io.IOException;

public class Block {
    int N, M, n, p;
    int[][] matrix;
    int[][] convMatrix;
    int[][] resultMatrix;
    String filename;

    public Block(int N, int M, int n, int p, int[][] matrix, int[][] convolutionMatrix, String filename) {
        this.N = N;
        this.M = M;
        this.n = n;
        this.p = p;
        this.matrix = matrix;
        this.convMatrix = convolutionMatrix;
        this.filename = filename;
    }

    public int[][] run() throws InterruptedException {
        long startTime = System.nanoTime();
        resultMatrix = new int[N][M];
        int threadsMax = Math.max(1, p);
        int blocksPerDim = Math.max(1, (int) Math.ceil(Math.sqrt(threadsMax)));
        int rowsPerBlock = (int) Math.ceil((double) N / blocksPerDim);
        int colsPerBlock = (int) Math.ceil((double) M / blocksPerDim);

        java.util.List<int[]> blocks = new java.util.ArrayList<>();
        for (int bi = 0; bi < blocksPerDim; bi++) {
            int startRow = bi * rowsPerBlock;
            int endRow   = Math.min(N, startRow + rowsPerBlock);
            if (startRow >= endRow) continue;

            for (int bj = 0; bj < blocksPerDim; bj++) {
                int startCol = bj * colsPerBlock;
                int endCol   = Math.min(M, startCol + colsPerBlock);
                if (startCol >= endCol) continue;

                blocks.add(new int[]{startRow, endRow, startCol, endCol});
            }
        }

        int idx = 0;
        while (idx < blocks.size()) {
            int batch = Math.min(threadsMax, blocks.size() - idx);
            Thread[] wave = new Thread[batch];

            for (int t = 0; t < batch; t++, idx++) {
                int[] b = blocks.get(idx);
                wave[t] = new BlockThread(b[0], b[1], b[2], b[3]);
                wave[t].start();
            }
            for (Thread t : wave) t.join();
        }

        long endTime = System.nanoTime();
        System.out.println("\nBlock: " + (endTime - startTime) + " ns");
        writeToFile(resultMatrix, filename);
        return resultMatrix;
    }


    private void writeToFile(int[][] resultMatrix, String filename) {
        try (FileWriter writer = new FileWriter(filename)) {
            writer.write("\nFinal Result is "+ resultMatrix[N/2][M/2]+ "\n");
            for (int[] row : resultMatrix) {
                for (int value : row)
                    writer.write(value + " ");
                writer.write("\n");
            }
        } catch (IOException e) {
            System.out.println("An error occurred while writing to the file.");
            e.printStackTrace();
        }
    }

    class BlockThread extends Thread {
        private final int startRow, endRow;
        private final int startCol, endCol;

        public BlockThread(int startRow, int endRow, int startCol, int endCol) {
            this.startRow = startRow;
            this.endRow = endRow;
            this.startCol = startCol;
            this.endCol = endCol;
        }

        @Override
        public void run() {
            final int w = n / 2;
            final int rMax = N - 1;
            final int cMax = M - 1;

            for (int row = startRow; row < endRow; row++) {
                for (int col = startCol; col < endCol; col++) {
                    int sum = 0;
                    for (int ki = -w; ki <= w; ki++) {
                        int r = row + ki;
                        if (r < 0) r = 0;
                        else if (r > rMax) r = rMax;
                        for (int kj = -w; kj <= w; kj++) {
                            int c = col + kj;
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
