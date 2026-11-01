//package HalfDuplex;

import java.io.*;
import java.net.*;

public class Server {
    public static void main(String[] args) throws Exception {
        ServerSocket server = new ServerSocket(7000);
        System.out.println("Half Duplex Server waiting...");

        Socket client = server.accept();
        BufferedReader reader = new BufferedReader(new InputStreamReader(client.getInputStream()));
        PrintWriter writer = new PrintWriter(client.getOutputStream(), true);

        String msg = reader.readLine();
        System.out.println("Client says: " + msg);

        writer.println("Server received your message!");

        client.close();
        server.close();
    }
}
