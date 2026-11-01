import java.io.*;
import javax.net.ssl.*;
import java.util.*;

class mail {

  private static DataOutputStream dos;
  public static BufferedReader br;

  public static void main(String argv[]) throws Exception {
    String user ="s2312076106@ru.ac.bd";
    String pass = "vyqthunzdckbhwps";

    String username =new String(Base64.getEncoder().encode(user.getBytes()));
    String password =new String(Base64.getEncoder().encode(pass.getBytes()));
    SSLSocket s = (SSLSocket) SSLSocketFactory.getDefault().createSocket("smtp.gmail.com", 465);
    dos = new DataOutputStream(s.getOutputStream());
    br = new BufferedReader(new InputStreamReader(s.getInputStream()));
    send("EHLO smtp.gmail.com\r\n");
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());
            System.out.println("SERVER: "+ br.readLine());

    send("AUTH LOGIN\r\n");
            System.out.println("SERVER: "+ br.readLine());

    send(username + "\r\n");
            System.out.println("SERVER: "+ br.readLine());

    send(password + "\r\n");
            System.out.println("SERVER: "+ br.readLine());

    send("MAIL FROM:<s2312076106@ru.ac.bd>\r\n");
            System.out.println("SERVER: "+ br.readLine());

   send("RCPT TO:<asif@ru.ac.bd>\r\n");
   // send("RCPT TO:<maishatouhid1982004@gmail.com>\r\n");
            System.out.println("SERVER: "+ br.readLine());

    send("DATA\r\n");
          System.out.println("SERVER: "+ br.readLine());

    send("FROM: s2312076106@ru.ac.bd\r\n");
    send("TO: asif@ru.ac.bd\r\n");
   // send("TO: maishatouhid1982004@gmail.com\r\n");
    send("Subject: TestMail"  + "\r\n");
   // send("\r\n");  
    send("Name: Maisha Binta Touhid\r\n");
    send("Roll: 2312076106\r\n");
    send("MAC Address: 14:7f:ce:c0:94:fd\r\n");
    send("THIS IS A TEST EMAIL. THANK YOU\r\n");
    send(".\r\n");
        System.out.println("SERVER: "+ br.readLine());

    send("QUIT\r\n");
    System.out.println("SERVER: "+ br.readLine());
  }

  private static void send(String s) throws Exception {
    dos.writeBytes(s);
    Thread.sleep(1000);
    System.out.println("CLIENT: " + s);
  }
}