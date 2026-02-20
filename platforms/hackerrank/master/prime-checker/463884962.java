import java.io.*;
import java.util.*;
import java.text.*;
import java.math.*;
import java.util.regex.*;
import java.lang.reflect.*;
import static java.lang.System.in;

// Write your Prime class here
class Prime {
    public void checkPrime(int... numbers) {
        // Iterate through the variable arguments
        for (int num : numbers) {
            boolean isPrime = true;
            
            // 0 and 1 are not prime numbers
            if (num < 2) {
                isPrime = false;
            } else {
                // Check for factors up to the square root of the number
                for (int i = 2; i <= Math.sqrt(num); i++) {
                    if (num % i == 0) {
                        isPrime = false;
                        break;
                    }
                }
            }
            
            // Print the number if it passes the prime check
            if (isPrime) {
                System.out.print(num + " ");
            }
        }
        // Print a newline after checking all arguments in the current method call
        System.out.println();
    }
}

public class Solution {
    public static void main(String[] args) {
        try{
        BufferedReader br=new BufferedReader(new InputStreamReader(in));
        int n1=Integer.parseInt(br.readLine());
        int n2=Integer.parseInt(br.readLine());
        int n3=Integer.parseInt(br.readLine());
        int n4=Integer.parseInt(br.readLine());
        int n5=Integer.parseInt(br.readLine());
        Prime ob=new Prime();
        ob.checkPrime(n1);
        ob.checkPrime(n1,n2);
        ob.checkPrime(n1,n2,n3);
        ob.checkPrime(n1,n2,n3,n4,n5);
        Method[] methods=Prime.class.getDeclaredMethods();
        Set<String> set=new HashSet<>();
        boolean overload=false;
        for(int i=0;i<methods.length;i++){
            if(set.contains(methods[i].getName())){
                overload=true;
                break;
            }
            set.add(methods[i].getName());
            
        }
        if(overload){
            throw new Exception("Overloading not allowed");
        }
        }
        catch(Exception e){
            System.out.println(e);
        }
    }
}
