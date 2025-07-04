using System;
using System.Collections;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.Remoting.Channels;
using System.Text;
using System.Threading.Tasks;
using static finalLab_Evaluation_question2.Program;

namespace finalLab_Evaluation_question2
{
    internal class Program
    {
        public class product
        {
            public product(string productID, string productName, double price, int quantity)
            {
                this.productID = productID;
                this.productName = productName;
                this.price = price;
                this.quantity = quantity;
            }

            public string productID { get; set; }
            public string productName { get; set; }
            public double price { get; set; }

            public int quantity { get; set; }


            public void displayProduct()
            {

                Console.WriteLine($"product id: {productID}, product name : {productName}, price : {price}, quantity {quantity} ");
            }

        }

        public abstract class inventoryItem
        {
            public abstract void addToInventory(product p);
            public abstract void delFromInventory(product p);
            public abstract void displayInventory();


        }

        public interface Istorable
        {
            void store(product p);
        }

        public interface Isellable
        {
            void sell(product p);
        }

        public class inventoryManager : inventoryItem, Istorable, Isellable
        {
            public List<product> products = new List<product>();

            public override void addToInventory(product p)
            {
                products.Add(p);
                Console.WriteLine($"product with id {p.productID} has been added to inventory");
            }

            public override void delFromInventory(product p)
            {
                products.Remove(p);
                Console.WriteLine($"product with id {p.productID} has been deleted from inventory");

            }

            public override void displayInventory()
            {
                foreach (product p in products)
                {

                    Console.WriteLine($"product ID: {p.productID}, product name : {p.productName}, product price  : {p.price}, product quantity : {p.quantity} ");
                }
            }

            public void sell(product p)
            {
                p.quantity--;
                Console.WriteLine($"the product was sold and the new quantity is {p.quantity}");
            }

            public void store(product p)
            {
                foreach (product p1 in products)
                {
                    if (p1.productID == p.productID)
                    {
                        p.quantity++;
                    }
                }
                Console.WriteLine($"existing product stored and the new quantity is {p.productID}");

            }
        }
        static void Main(string[] args)
        {
            product p1 = new product("001", "milk", 50000, 50);
            product p2 = new product("002", "chicken", 60000, 20);
            product p3 = new product("003", "beef", 70000, 40);
            product p4 = new product("004", "stake", 70000, 30);
            product p5 = new product("005", "pringles", 45000, 33);


            inventoryManager IM = new inventoryManager();

            IM.addToInventory(p1);
            IM.addToInventory(p2);

            Console.WriteLine("-----------------------------------------------------------------------------------");
            IM.displayInventory();

            Console.WriteLine("-----------------------------------------------------------------------------------");

            IM.delFromInventory(p1);
            IM.delFromInventory(p2);

            Console.WriteLine("displaying after selling all products so basically nothing should display");
            IM.displayInventory();

            Console.WriteLine("-----------------------------------------------------------------------------------");

            Console.WriteLine("adding products again");

            IM.addToInventory(p3);
            IM.addToInventory(p1);

            IM.displayInventory();

            Console.WriteLine("-----------------------------------------------------------------------------------");

            Console.WriteLine("only selling the product so only quantity should change");

            IM.store(p1);
            IM.sell(p3);

            IM.displayInventory();








































            //non generic collections
            //In the context of collections or classes, a non-generic class or method is not tied to a specific data type.
            //It can work with objects of any type because it doesn't specify the type of data it operates on.


            //generic collections
            //In contrast, generic classes and methods are designed to work with specific data types.
            //They allow you to specify the type of data they will operate on at compile time, providing stronger type safety.

            Console.WriteLine("-----------------------------------------------------------------------------------");
            //YO THE FOLLOWING CODE IS JUST PRACTICE MA DAWG
            Console.Clear();

            //ARRAY LISTS DAWG-----------------------------------------------------------------------------------------------------------------------------
            Console.WriteLine("ARRAY LISTS");
            ArrayList arrayList = new ArrayList();

            arrayList.Add(p1);
            arrayList.Add(p2);
            arrayList.Add(p3);
            arrayList.Add(p4);
            arrayList.Add(p5);


            foreach (product i in arrayList)
            {
                i.displayProduct();
            }
            Console.WriteLine("REMOVING ELEMENTS FROM THE ARRAYLIST");
            arrayList.RemoveAt(3);//p4 should be removed here
            arrayList.Remove(p5);
            foreach (product i in arrayList)
            {
                i.displayProduct();
            }
            Console.WriteLine("CHECKING IF THE ARRAYLIST CONTAINS THE OBJECT");
            Console.Write(arrayList.Contains(p1) + "\n");//should be TRUE
            Console.Write(arrayList.Contains(p4) + "\n");//should be FALSE
            Console.WriteLine("CLEARING THE ARRAYLIST");
            arrayList.Clear();
            foreach (product i in arrayList)
            {
                i.displayProduct();
            }

            Console.ReadLine();

            Console.Clear();

            Console.WriteLine("-----------------------------------------------------------------------------------");
            //HASH TABLES DAWG----------------------------------------------------------------------------------------------------------------------------
            Console.WriteLine("HASH TABLES");

            Hashtable hashtable = new Hashtable();
            hashtable.Add("22-NTU-CS-1167", "THATS ME DAWG");// so there are two parameters here, one is the key and the other is the value
            hashtable.Add("22-NTU-CS-1175", "THATS MA DAWG, DAWG");
            hashtable.Add("22-NTU-CS-1143", "THATS MA OTHER DAWG, DAWG");
            hashtable.Add("22-NTU-CS-1135", "THATS MA OTHER OTHER DAWG, DAWG");
            hashtable.Add("22-NTU-CS-1163", "THATS MA OTHER OTHER OTHER DAWG, DAWG");
            hashtable.Add("22-NTU-CS-1154", "THATS MA OTHER OTHER OTHER OTHER DAWG, DAWG");

            foreach (DictionaryEntry entry in hashtable)//dictionary entry hold the key and the value in it and we use that to access the hashtables
                                                        //and print the values in pairs
            {
                Console.WriteLine(entry.Key + "\t" + entry.Value);
            }
            //the order in which the object got printed was random bcz the control flow kinda moves differnetly, the hashtable is created and then
            //and then when we fetch these object, they arent fetched using indexes, they,re are retrieved through the hashcode of the key that is 
            //stored in the dictionary so the order will always be kinda random since the storage of the indivdual pairs is random
            //by pains i mean the pair of key and value

            //but what if you dont wanna use this dictionary entry crap and wanna iterate through the hashtable in some other way DAWG?

            Console.ReadLine();

            Console.Clear();
            Console.WriteLine("HASH TABLES WITHOUT DICTIONARY ENTRY");

            foreach (var key in hashtable.Keys)
            {
                Console.WriteLine(key);
            }

            //so what if you want the values too?
            foreach (var values in hashtable.Values)
            {
                Console.WriteLine(values);
            }//its just so much more conveinient to use dictionary list cz you can print it all in pairs simply




            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("SORTED LISTS");

            //SORTED LISTS DAWG---------------------------------------------------------------------------------------------------------------------------
            //its a combination of an array and a hashtable as it uses both indexes along with keys
            //if you access using indexes then it acts as an arraylist and if you access using keys then its a hash table

            SortedList sortedlist = new SortedList();//the parameters are not specified here so its NON GENERIC
            sortedlist.Add("2005", "bat man begins");
            sortedlist.Add("2008", "the dark knight");
            sortedlist.Add("2013", "the dark knight rises");
            //data type needs to be consistent

            //accessing using key so hashtable approach
            foreach (DictionaryEntry entry in sortedlist)
            {
                Console.WriteLine(entry.Key + "\t" + entry.Value);
            }

            for (int i = 0; i < sortedlist.Count; i++)
            {
                Console.WriteLine(sortedlist.GetByIndex(i));//the value at index 0 and so on, not ganna print the key
            }


            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("STACKS");

            //STACKS DAWG---------------------------------------------------------------------------------------------------------------------------
            //LAST IN, FIRST OUT FORMATION

            Stack stack = new Stack();
            stack.Push("yo");
            stack.Push("dawg");
            stack.Push("how");
            stack.Push("you");
            stack.Push("doin");

            foreach (var i in stack)
            {
                Console.WriteLine(i);
            }//observe that the order will be reversed since its last in, FIRST OUT

            //peeking, popping 

            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine(stack.Peek());//returns the object at the top of the stack without removing it, and top means LAST VALUE YOU ENTERED
            Console.WriteLine(stack.Pop());//returns the value like before but now it got removed as well so now its ganna print the value thats next in line
            Console.WriteLine(stack.Pop());
            Console.WriteLine(stack.Pop());




            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("QUEUE");

            //QUEUES DAWG---------------------------------------------------------------------------------------------------------------------------
            //FIRST IN, FIRST OUT FORMATION

            Queue queue = new Queue();
            queue.Enqueue("hola");
            queue.Enqueue("senior");
            queue.Enqueue("la");
            queue.Enqueue("esta");
            queue.Enqueue("bonito");


            foreach (var i in queue)
            {
                Console.WriteLine(i);
            }

            queue.Dequeue();
            queue.Dequeue();//removal
            queue.Dequeue();

            foreach (var i in queue)
            {
                Console.WriteLine(i);
            }




            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("LISTS");

            //LISTS DAWG---------------------------------------------------------------------------------------------------------------------------
            //studied this before, just some new built in methods that we havent seen before


            List<int> list = new List<int>();
            list.Add(100);
            list.Add(200);
            list.Add(300);
            list.Add(400);
            list.Add(600);
            list.Add(700);
            list.Add(800);
            list.Add(900);
            list.Add(1000);
            list.Add(1100);



            Console.Write(list.BinarySearch(100) + "\n");//positive value if it exists
            Console.Write(list.BinarySearch(500) + "\n");//negative value if it doesnt exist

            foreach (int i in list)
            {
                Console.WriteLine(i);
            }

            Console.WriteLine("-----------------------------------------------------------------------------------");

            Console.WriteLine("\n" + list.IndexOf(400));//returns the index of that object that you passed into the list, the first occurance of that 
                                                        //object in case its repeated...........LastIndexOf would return the last occurance

            Console.WriteLine("-----------------------------------------------------------------------------------");

            list.RemoveRange(0, 5);//the first parameter is the starting index and the second is the number of values you want to remove
            //so index 0 to 4 will be removed in this case

            foreach (int i in list)
            {
                Console.WriteLine(i);
            }


            Console.WriteLine("-----------------------------------------------------------------------------------");
            list.Reverse();//to reverse the list simply, could do this with a starting index and number of values too just like remove range

            foreach (int i in list)
            {
                Console.WriteLine(i);
            }

            Console.WriteLine("-----------------------------------------------------------------------------------");
            list.Sort();//sort the list in ascending order

            foreach (int i in list)
            {
                Console.WriteLine(i);
            }
            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("DICTIONARY");

            //DICTIONARY DAWG---------------------------------------------------------------------------------------------------------------------------
            //its the same thing as hashtable basically, a pair where one thing is the key and the other is the value



            //in the inialization below, the data types are hard coded
            Dictionary<int, string> dictionary = new Dictionary<int, string>();//the int is the key and the string is the value
            dictionary.Add(1, "C#");
            dictionary.Add(2, "Java");
            dictionary.Add(3, "C++");
            dictionary.Add(4, "Python");

            foreach (var entry in dictionary)// keyvaluepair is a format we can use with the dictionary collection to print the pairs
                                                                   //keyvaluepair was used in the slide but it is not important, could just replace it with var 
            {
                Console.Write(entry.Key + "\t");
                Console.WriteLine(entry.Value);
            }


            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("SORTED LIST WITH HARD CODED DATA TYPES");

            //SORTED LIST but generic this time DAWG---------------------------------------------------------------------------------------------------------------------------
            //the data types are there so its generic



            SortedList<string, string> sortedlisttwo = new SortedList<string, string>();//the parameters are specified so its GENERIC
            sortedlisttwo.Add("CS101", "Programming Fundamentals");
            sortedlisttwo.Add("CS201", "OO Programming");
            sortedlisttwo.Add("CS301", "Web Development");
            sortedlisttwo.Add("CS401", "Mobile Development");

            foreach (KeyValuePair<string, string> kvp in sortedlisttwo)
            {
                Console.Write(kvp.Key + "\t"); Console.WriteLine(kvp.Value);
            }




            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("STACKS BUT GENERIC THIS TIME");

            //STACKS BUT GENERIC DAWG---------------------------------------------------------------------------------------------------------------------------
            //HARD CODED DATA TYPE DAWGGGGG


            Stack<string> stack_generic = new Stack<string>();
            stack_generic.Push("One");
            stack_generic.Push("Two");
            stack_generic.Push("Three");
            stack_generic.Push("Four");
            stack_generic.Push("Five");

            foreach (var obj in stack_generic)
            {
                Console.WriteLine(obj);
            }





            Console.ReadLine();
            Console.Clear();


            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("QUEUE BUT GENERIC THIS TIME");

            //QUEUE BUT GENERIC DAWG---------------------------------------------------------------------------------------------------------------------------
            //HARD CODED DATA TYPE DAWGGGGG





            Queue<string> msg = new Queue<string>();
            msg.Enqueue("First Message");
            msg.Enqueue("Second Message");
            msg.Enqueue("Third Message");
            msg.Enqueue("Fourth Message");

            Console.WriteLine("Dequeue->{0}", msg.Dequeue());
            Console.WriteLine("Peek->{0}", msg.Peek());
            Console.WriteLine("Dequeue->{0}", msg.Dequeue());
            Console.WriteLine("Peek->{0}", msg.Peek());

            Console.WriteLine("Displaying Queue Items------");
            foreach (string msgs in msg)
                Console.WriteLine(msgs);


            Console.ReadLine();
            Console.Clear();



















            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("GENERIC METHOD EXAMPLE");

            //generic method example, we gave it data type after the whole intialization
            //this would be hella useful when it comes to method overloading with different data types and shit
            int[] intArray = { 10, 20, 30, 40, 50 };
            Display(intArray);

            string[] stringArray = { "yo", "this", "is", "a string", " dawg" };
            Display(stringArray);







            Console.ReadLine();
            Console.Clear();

            Console.WriteLine("-----------------------------------------------------------------------------------");
            Console.WriteLine("GENERIC ClASS EXAMPLE");


            generic_class<int> g1 = new generic_class<int>(5, 10);//so we got a class with int data members here
            generic_class<string> g2 = new generic_class<string>("string", "bro");//and now we got a class with string data members here

            generic_class_multi<int, string> g3 = new generic_class_multi<int, string>(1, "string");//multiple generic data types
            generic_class_multi<bool, DateTime> g4 = new generic_class_multi<bool, DateTime>(true, new DateTime(2024, 1, 18));



            //WHEN WE USE OPERATORS WITH VARIABLES THAT HAVE A GENERIC DATA TYPE, IT WILL CAUSE AN ERROR AS WE CANT APPLY OPERATORS TO A TYPE PARAMETER
            //TO SOLVE THIS WE CAN PUT OPERATOR CONSTRAINTS BY USING OPERATOR OVERLOADING...................or by using DYNAMIC
            BasicMath<int> BM_int = new BasicMath<int>();
            Console.WriteLine(BM_int.Add(5, 10));

            BasicMath<double> BM_double = new BasicMath<double>();
            Console.WriteLine(BM_double.Add(5.64634, 10.243534));

        }




        //using DYNAMIC to then use operator with generic arguments
        public class BasicMath<T>
        {
            //public T wrong_Add(T arg1, T arg2)
            //{
            //     T dynamicArg1 = arg1;
            //     T dynamicArg2 = arg2;
            //    return dynamicArg1 + dynamicArg2;
            //}
            public T Add(T arg1, T arg2)
            {
                dynamic dynamicArg1 = arg1;
                dynamic dynamicArg2 = arg2;
                return dynamicArg1 + dynamicArg2;
            }

            public T Subtract(T arg1, T arg2)
            {
                dynamic dynamicArg1 = arg1;
                dynamic dynamicArg2 = arg2;
                return dynamicArg1 - dynamicArg2;
            }

            public T Multiply(T arg1, T arg2)
            {
                dynamic dynamicArg1 = arg1;
                dynamic dynamicArg2 = arg2;
                return dynamicArg1 * dynamicArg2;
            }

            public T Divide(T arg1, T arg2)
            {
                dynamic dynamicArg1 = arg1;
                dynamic dynamicArg2 = arg2;
                return dynamicArg1 / dynamicArg2;
            }
        }




        //GENERICCCCCCCCCCCCC METHODD DAWGGGGG, outside of the main btw
        public static void Display<T>(T[] array)
        {
            for (int i = 0; i < array.Length; i++)
            {
                Console.WriteLine(array[i]);
            }
        }


        //GENERIC CLASSSSSSSSSSSSSSSSSS DAWGGGGGGGGGG

        public class generic_class<T>
        {
            public T a { get; set; }
            public T b { get; set; }

            public generic_class(T A, T B)
            {
                a = A;
                b = B;
            }

            public T get()
            {
                return a;
            }


        }

        public class generic_class_multi<I, S>
        {
            public I a { get; set; }
            public S b { get; set; }

            public generic_class_multi(I A, S B)
            {
                a = A;
                b = B;
            }
            public I get()
            {
                return a;
            }


        }

        //  GENERIC INTERFACEEEEEEEEEEEE
        public interface Icomparable<T>
        {
            int CompareTo(T obj);
        }








        //OPERATOR OVERLOADINGGGGGGGGGGGGGGGGGGGGGGGGGGG
        public class Point
        {
            public int X { get; set; }
            public int Y { get; set; }

            public Point(int xVal, int yVal)
            {
                X = xVal;
                Y = yVal;
            }

            public override string ToString()
            {
                return string.Format("[{0}, {1}]", X, Y);
            }



            public static Point operator +(Point p1, Point p2)
            {
                return new Point(p1.X + p2.X, p1.Y + p2.Y);
            }

            public static Point operator -(Point p1, Point p2)
            {
                return new Point(p1.X - p2.X, p1.Y - p2.Y);
            }
        }

    }
}