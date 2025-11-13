import java.io.*;
import java.net.*;
import java.util.*;

public class Mserver {
    private static Set<ClientHandler> clientHandlers = new HashSet<>(); // to keep track of connected clients

    public static void main(String[] args) throws IOException {
        ServerSocket serverSocket = new ServerSocket(5001); // create server socket on port 5001
        System.out.println("Server listening on port 5001...");

        while (true) {
            Socket socket = serverSocket.accept(); // accept incoming client connection
            System.out.println("New client connected: " + socket.getInetAddress());

            ClientHandler handler = new ClientHandler(socket); // create a handler for the client
            clientHandlers.add(handler); // add handler to the set
            new Thread(handler).start(); // start a new thread for the client
        }
    }

    public static void broadcast(String message, ClientHandler sender) {
        for (ClientHandler client : clientHandlers) {
            if (client != sender) {
                client.sendMessage(message); // send message to all clients except the sender
            }
        }
    }

    static class ClientHandler implements Runnable { // handler for each client
        private Socket socket; // client socket
        private BufferedReader input; // to read messages from the client
        private PrintWriter output; // to send messages to the client

        public ClientHandler(Socket socket) throws IOException {
            this.socket = socket;
            input = new BufferedReader(new InputStreamReader(socket.getInputStream())); // input stream from client
            output = new PrintWriter(socket.getOutputStream(), true); // auto-flush enabled output stream 
        }

        @Override
        public void run() { // main logic for handling client messages
            try {
                String message;
                while ((message = input.readLine()) != null) {

                    System.out.println("Received: " + message);
                    Mserver.broadcast(message, this); // broadcast message to other clients
                }
                socket.close();
                Mserver.clientHandlers.remove(this);
            } catch (IOException e) {
                System.out.println("Client disconnected: " + socket.getInetAddress());
            }
        }

        public void sendMessage(String message) {
            output.println(message);
        }
    }
}
