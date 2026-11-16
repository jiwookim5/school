import java.util.ArrayList;
import java.util.Scanner;

public class AppendixBook extends Book {
    ArrayList<String> appendixList = new ArrayList<>();

    @Override
    void read(Scanner scan) {
        super.read(scan);

        int count = scan.nextInt();
        for (int i = 0; i < count; i++) {
            appendixList.add(scan.next());
        }
    }

    @Override
    void printBookType() {
        IO.print("[부록책] ");
    }

    @Override
    public void print() {
        super.print();

        IO.print("\t별책: ");
        for (String appendix : appendixList) {
            System.out.print(appendix + " ");
        }
        IO.println();
    }

    @Override
    public boolean matches(String kwd) {
        if (super.matches(kwd)) return true;

        if ("부록책".equals(kwd)) return true;
        for (String appendix : appendixList) {
            if (appendix.contains(kwd))
                return true;
        }
        return false;
    }
}