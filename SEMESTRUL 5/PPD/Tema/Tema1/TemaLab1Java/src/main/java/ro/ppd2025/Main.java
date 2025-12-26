package ro.ppd2025;
import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileWriter;
import java.io.IOException;
import java.util.Arrays;
import java.util.Scanner;
import java.util.Random;

import static java.lang.Integer.parseInt;

public class Main {

    private static int N, M, n, p;
    private static int[][] matrix;
    private static int[][] convolutionMatrix;

    private static void readFromFile(String filename) throws FileNotFoundException {
        Scanner data = new Scanner(new File(filename));

        N = data.nextInt();
        M = data.nextInt();
        n = data.nextInt();
        p = data.nextInt();

        matrix = new int[N][M];
        for (int row = 0; row < N; row++)
            for (int col = 0; col < M; col++)
                matrix[row][col] = data.nextInt();

        convolutionMatrix = new int[n][n];
        for (int row = 0; row < n; row++)
            for (int col = 0; col < n; col++)
                convolutionMatrix[row][col] = data.nextInt();
    }
    private static void generateInputFile(String filename, int N, int M, int n, int p) {
        Random rand = new Random();
        try (FileWriter writer = new FileWriter(filename)) {
            writer.write(N + "\n" + M + "\n" + n + "\n" + p + "\n");
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < M; j++) {
                    int val = rand.nextInt(41) + 10;
                    writer.write(val + (j < M - 1 ? " " : ""));
                }
                writer.write("\n");
            }
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    int val = rand.nextInt(2);
                    writer.write(val + (j < n - 1 ? " " : ""));
                }
                writer.write("\n");
            }
            System.out.println("Fișierul " + filename + " a fost generat cu succes!");
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    public static boolean filesAreEqual(String path1, String path2) {
        try (java.io.FileInputStream f1 = new java.io.FileInputStream(path1);
             java.io.FileInputStream f2 = new java.io.FileInputStream(path2)) {

            if (new java.io.File(path1).length() != new java.io.File(path2).length())
                return false;

            int b1, b2;
            do {
                b1 = f1.read();
                b2 = f2.read();
                if (b1 != b2) return false;
            } while (b1 != -1);

            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        }
    }

    /*public static void main(String[] args) throws FileNotFoundException, InterruptedException {
        //generateInputFile("C:\\PPD\\Tema\\Tema1\\TemaLab1Java\\src\\main\\resources\\configuratie_1034.txt", 10, 10, 3, 4);
        //generateInputFile("C:\\PPD\\Tema\\Tema1\\TemaLab1Java\\src\\main\\resources\\configuratie_100054.txt", 1000, 1000, 5, 4);
        //generateInputFile("C:\\PPD\\Tema\\Tema1\\TemaLab1Java\\src\\main\\resources\\configuratie_101000054.txt", 10, 10000, 5, 4);
        //generateInputFile("C:\\PPD\\Tema\\Tema1\\TemaLab1Java\\src\\main\\resources\\configuratie_100001054.txt", 10000, 10, 5, 4);
        //generateInputFile("C:\\PPD\\Tema\\Tema1\\TemaLab1Java\\src\\main\\resources\\configuratie_1000054.txt", 10000, 10000, 5, 4);
        int[][] resultMatrix;
        readFromFile("C:\\PPD\\Tema\\Tema1\\TemaLab1Java\\src\\main\\resources\\configuratie_1034.txt");

        //Sequential seq = new Sequential(N, M, n, borderedMatrix, convolutionMatrix, "output_sequential.txt");
        //resultMatrix = seq.run();
        //System.out.println("Sequential version finished.");

        Horizontal horizontal = new Horizontal(N, M, n, p, borderedMatrix, convolutionMatrix, "result_horizontal.txt");
        resultMatrix = horizontal.run();
        System.out.println("Horizontal version finished.");

        //Vertical vertical = new Vertical(N, M, n, p, borderedMatrix, convolutionMatrix, "result_vertical.txt");
        //resultMatrix = vertical.run();
        //System.out.println("Vertical version finished.");

        //Block block = new Block(N, M, n, p, borderedMatrix, convolutionMatrix, "result_block.txt");
        //resultMatrix = block.run();
        //System.out.println("Block version finished.");

        //Delta delta = new Delta(N, M, n, p, borderedMatrix, convolutionMatrix, "result_delta.txt");
        //resultMatrix = delta.run();
        //System.out.println("Delta version finished.");
    }*/
    public static void main(String[] args) throws FileNotFoundException, InterruptedException {
        if(args.length<2){
            System.out.println("Please provide number of threads and input file path as arguments.");
            return;
        }
        int[][] resultMatrix;
        readFromFile(args[1]);
        p = Integer.parseInt(args[0]);
        Sequential seq = new Sequential(N, M, n, matrix, convolutionMatrix, "result_sequential.txt");
        resultMatrix = seq.run();

        Horizontal horizontal = new Horizontal(N, M, n, p, matrix, convolutionMatrix, "result_horizontal.txt");
        resultMatrix = horizontal.run();

        Vertical vertical = new Vertical(N, M, n, p, matrix, convolutionMatrix, "result_vertical.txt");
        resultMatrix = vertical.run();

        Block block = new Block(N, M, n, p, matrix, convolutionMatrix, "result_block.txt");
        resultMatrix = block.run();

        Delta delta = new Delta(N, M, n, p, matrix, convolutionMatrix, "result_delta.txt");
        resultMatrix = delta.run();

        //System.out.println(filesAreEqual("result_sequential.txt", "result_horizontal.txt"));
        //System.out.println(filesAreEqual("result_sequential.txt", "result_vertical.txt"));
        //System.out.println(filesAreEqual("result_sequential.txt", "result_delta.txt"));
        //System.out.println(filesAreEqual("result_sequential.txt", "result_block.txt"));

    }
}