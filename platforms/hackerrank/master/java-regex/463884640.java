import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.Scanner;

public class Solution {

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        while (in.hasNext()) {
            String IP = in.next();
            System.out.println(IP.matches(new MyRegex().pattern));
        }
        in.close();
    }
}

// Write your code here
class MyRegex {
    /* * Regular Expression pattern for a number from 0 to 255 
     * [01]?\\d{1,2}  -> Matches 0 to 199 (including leading zeros like 0, 00, 099, 199)
     * 2[0-4]\\d      -> Matches 200 to 249
     * 25[0-5]        -> Matches 250 to 255
     */
    String num = "([01]?\\d{1,2}|2[0-4]\\d|25[0-5])";
    
    // Combine 4 numbers separated by literal dots
    public String pattern = num + "\\." + num + "\\." + num + "\\." + num;
}
