// package HalfDuplex;

import java.io.*;
import java.net.*;

public class Client {
    public static void main(String[] args) throws Exception {
        Socket socket = new Socket("127.0.0.1", 7000);

        PrintWriter writer = new PrintWriter(socket.getOutputStream(), true);
        BufferedReader reader = new BufferedReader(new InputStreamReader(socket.getInputStream()));

        writer.println("Hello Server!");

        String reply = reader.readLine();
        System.out.println("Server replied: " + reply);

        socket.close();
    }
}
