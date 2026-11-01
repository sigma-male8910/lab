import java.io.*;
import java.net.*;

public class Client {
    public static void main(String[] args) throws Exception {
        Socket socket = new Socket("127.0.0.1", 6000);

        PrintWriter writer = new PrintWriter(socket.getOutputStream(), true);
        writer.println("This is a one-way message");

        System.out.println("Message sent, not expecting reply");
        socket.close();
    }
}
