
import java.util.*;

public class LongestBalancedSubarray {

    public static int longestBalancedSubarray(int[] arr) {

        HashMap<String, Integer> map = new HashMap<>();

        int count0 = 0;
        int count1 = 0;
        int count2 = 0;

        int maxLen = 0;

        map.put("0#0", -1);

        for (int i = 0; i < arr.length; i++) {

            if (arr[i] == 0) {
                count0++;
            }
            else if (arr[i] == 1) {
                count1++;
            }
            else {
                count2++;
            }

            int diff1 = count0 - count1;
            int diff2 = count1 - count2;

            String key = diff1 + "#" + diff2;

            if (map.containsKey(key)) {

                int previousIndex = map.get(key);

                int length = i - previousIndex;

                maxLen = Math.max(maxLen, length);

            }
            else {
                map.put(key, i);
            }
        }

        return maxLen;
    }

    public static void main(String[] args) {

        Scanner sc = new Scanner(System.in);

        System.out.print("Enter array size: ");
        int n = sc.nextInt();

        int[] arr = new int[n];

        System.out.println("Enter array elements (0, 1, 2):");

        for (int i = 0; i < n; i++) {
            arr[i] = sc.nextInt();

            if (arr[i] < 0 || arr[i] > 2) {
                System.out.println("Invalid input! Enter only 0, 1, or 2.");
                sc.close();
                return;
            }
        }

        int result = longestBalancedSubarray(arr);

        System.out.println("Longest balanced subarray length: " + result);

        sc.close();
    }
}
