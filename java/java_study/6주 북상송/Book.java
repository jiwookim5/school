import java.util.ArrayList;
import java.util.Scanner;

public class Book {
    String name;
    String pub;
    String isbn;
    int year;
    ArrayList<String> authors = new ArrayList<>();
    int price;

    void read(Scanner scan) {
        name = scan.next();
        pub = scan.next();
        isbn = scan.next();
        year = scan.nextInt();

        while (true) {
            String token = scan.next();
            if (token.equals("0"))
                break;
            authors.add(token);
        }
        price = scan.nextInt();
    }

    // 책 종류 출력: 일반책
    public void printBookType() {
        IO.print("[일반책] ");
    }

    public void print() {
        printBookType();
        IO.print("%s(%s/%s/%d년) [%d원] 저자:"
		.formatted(name, pub, isbn, year, price));
        for (String author : authors) {
            IO.print("%s ".formatted(author));
        }
        IO.println();
    }

    // 제목, 출판사, ISBN, 저자 검색
    public boolean matches(String kwd) {
        if (name.contains(kwd)) return true;
        if (pub.contains(kwd)) return true;
        if (isbn.contains(kwd)) return true;
        if ((""2010+year).contentEquals(kwd)) return true;
        if ((""+price).contentEquals(kwd)) return true;
        for (String author : authors) {
            if (author.contains(kwd))
                return true;
        }
        return false;
    }
}