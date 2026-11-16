import java.util.Scanner;

public class Pen implements  Manageable{
    String name;
    float thick;
    int price;
    public void read(Scanner scan) {
        name = scan.next();
        thick = scan.nextFloat();
        price = scan.nextInt();
    }
    public void print() {
        System.out.print("%s %.lf %d원 \n". formatted(name, thick, price));
        public boolean matches(String kwd) {
            if (name.contains(kwd))
                return true ;
            return false;
        }
    }
}