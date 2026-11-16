import java.util.Scanner;

public class EBook extends Book {
    String url;
    String format;

    @Override
    public void read(Scanner scan) {
        super.read(scan);

        url = scan.next();
        format = scan.next();
    }

    @Override
    void printBookType() {
        IO.print("[전자책] ");
    }

    @Override
    void print() {
        super.print();
        IO.print("\t%s [%s]%n".formatted(url, format));
    }

    @Override
    public boolean matches(String kwd) {
        if (super.matches(kwd))
            return true;

        if ("전자책".equals(kwd)) return true;
        if (url.contains(kwd)) return true;
        return (format.equalsIgnoreCase(kwd));
    }
}