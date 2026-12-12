
import java.util.HashMap;
import java.util.Arrays;
import java.util.Scanner;

public class TwoSum {

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        System.out.print("Enter array size: ");
        int n = sc.nextInt();

        int[] nums = new int[n];

        System.out.println("Enter " + n + " array elements:");

        for (int i = 0; i < n; i++) {
            nums[i] = sc.nextInt();
        }

        System.out.print("Enter target: ");
        int target = sc.nextInt();

        HashMap<Integer, Integer> map = new HashMap<>();

        for (int i = 0; i < nums.length; i++) {

            int required = target - nums[i];

            if (map.containsKey(required)) {

                System.out.println("Indices: " +
                    Arrays.toString(
                        new int[]{map.get(required), i}
                    )
                );

                sc.close();
                return;
            }

            map.put(nums[i], i);
        }

        System.out.println("No two numbers found!");

        sc.close();
    }
}
