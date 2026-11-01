import java.io.*;
import java.net.*;

public class Server {
    public static void main(String[] args) throws Exception {
        ServerSocket server = new ServerSocket(6000);
        System.out.println("Simplex Server waiting...");

        Socket client = server.accept();
        BufferedReader reader = new BufferedReader(new InputStreamReader(client.getInputStream()));

        String msg = reader.readLine();
        System.out.println("Received: " + msg);
        System.out.println("No reply sent (Simplex)");

        client.close();
        server.close();
    }
}
