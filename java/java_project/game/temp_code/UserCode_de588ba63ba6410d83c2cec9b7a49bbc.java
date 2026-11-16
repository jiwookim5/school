import java.util.Scanner;
class Animal {
    String name;
    public Animal(String name) { this.name = name; }
    public void speak() { System.out.println(name + "이 운다"); }
}
class Dog extends Animal {
    public Dog(String name) { super(name); }
    @Override
    public void speak() { System.out.println(name + "이 멍멍 운다"); }
}

public class UserCode_de588ba63ba6410d83c2cec9b7a49bbc {
    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);
        String dogName = sc.nextLine();
        Dog dog = new Dog(dogName);
        dog.speak();
    }
}
