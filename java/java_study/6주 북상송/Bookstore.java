
import java.io.File;
import java.util.ArrayList;
import java.util.Scanner;

public class Bookstore {
    Scanner scan = new Scanner(System.in);
    ArrayList<Manageable> bookList = new ArrayList<>();

    void mymain() {
        readAllBooks();
        printAllBooks();
        searchMenu();
    }

    void readAllBooks() {
        Scanner filein = openFile("book4.txt");

        while (filein.hasNext()) {
            int type = filein.nextInt();
            Manageable book = switch(type) {
            case 1 -> new Book();
            case 2 -> new EBook();
            case 3 -> new AppendixBook();
            case 4 -> new Pen();
            default -> {
                throw new RuntimeException(
                        "잘못된 책 종류: " + type);
            }
            };

            book.read(filein);
            bookList.add(book);
        }

        filein.close();
    }

    void printAllBooks() {
        for (Manageable book : bookList) {
            book.print();
        }
    }

    void searchMenu() {
        while (true) {
            System.out.print("검색어 입력 (end: 종료): ");
            String kwd = scan.nextLine();

            if (kwd.equals("end"))
                break;
            boolean found = false;

            for (Manageable book : bookList) {
                if (book.matches(kwd)) {
                    book.print();
                    found = true;
                }
            }

            if (!found) {
                System.out.println("검색 결과가 없습니다.");
            }
        }
    }

    Scanner openFile(String filename) {
        try {
            return new Scanner(new File(filename));
        } catch (Exception e) {
            System.out.printf("파일 오픈 실패: %s%n", filename);
            throw new RuntimeException(e);
        }
    }

    public static void main(String[] args) {
        Bookstore store = new Bookstore();
        store.mymain();
    }
}