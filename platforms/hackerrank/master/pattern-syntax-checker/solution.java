import java.util.Scanner;
import java.util.regex.Pattern;
import java.util.regex.PatternSyntaxException;

public class Solution {
    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        // Read the number of test cases
        int testCases = Integer.parseInt(in.nextLine());
        
        while (testCases > 0) {
            String pattern = in.nextLine();
            
            try {

                Pattern.compile(pattern);
                System.out.println("Valid");
            } catch (PatternSyntaxException e) {
                // If a PatternSyntaxException is thrown, the pattern is invalid
                System.out.println("Invalid");
            }
            
            testCases--;
        }
        in.close();
    }
}
