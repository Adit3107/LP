import java.io.*;
import java.net.*;

public class Client1 {
    public static void main(String[] args) throws IOException {
        Socket socket = new Socket("10.117.179.147", 5001); // Connect to server

        BufferedReader input = new BufferedReader(new InputStreamReader(socket.getInputStream())); // Read from server
        PrintWriter output = new PrintWriter(socket.getOutputStream(), true); // Write to server
        BufferedReader console = new BufferedReader(new InputStreamReader(System.in)); // Read from console

        // Thread to receive messages from the server
        new Thread(() -> {
            String msg;
            try {
                while ((msg = input.readLine()) != null) {
                    System.out.println("Server: " + msg);
                }
            } catch (IOException e) {
                // handle silently or print minimal message
                System.out.println("Connection closed by server.");
            }
        }).start();

        String text;
        while ((text = console.readLine()) != null) { // Read from console
            output.println(text); // Send to server
        }

        socket.close(); // Close the connection
    }
}
