import java.util.Scanner;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;

public class Solution {

    public static void main(String[] args) {
        /* Read input from standard input */
        Scanner scanner = new Scanner(System.in);
        if (!scanner.hasNext()) {
            return;
        }
        String input = scanner.nextLine();
        scanner.close();
        
        try {
            /* Create a MessageDigest instance for SHA-256 */
            MessageDigest md = MessageDigest.getInstance("SHA-256");
            
            /* Add input bytes to digest and calculate the hash */
            byte[] hashBytes = md.digest(input.getBytes());
            
            /* Convert the byte array into a lowercase hexadecimal string */
            StringBuilder hexString = new StringBuilder();
            for (byte b : hashBytes) {
                // Use "%02x" to format the byte as a 2-character hex string, padded with zero
                hexString.append(String.format("%02x", b));
            }
            
            /* Print the resulting SHA-256 hash */
            System.out.println(hexString.toString());
            
        } catch (NoSuchAlgorithmException e) {
            System.err.println("SHA-256 algorithm not found.");
        }
    }
}
