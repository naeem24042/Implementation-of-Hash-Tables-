#include <iostream>
using namespace std;
// Here firstly i define the table size as my lab task requirement and fixed the value by using const
const int Size = 10;
// Here i used the 07 for sec hash function which is also given in my DSA lab final question of double hashing
const int Prime = 7;
// this is for empty slot and deleting slot for keys which we used in code instead of "Zero"
const int Empty = -1;
const int Deleted = -2;

// Here i used the Node structure for starting the hashing and storing data in it
struct Node
{
    int data;
    Node* next;
};
Node* Chain[Size];
int Linear[Size];
int Quad[Size];
int Double[Size];

int Hash1(int data)
{
    return data % Size;
}
// For Double hashing
int Hash2(int data)
{
    return Prime - (data % Prime);
}
void Initialize_data()
{
    for (int i = 0; i < Size; i++)
    {
// here i set intially chaining index = NULL and others are empty 
        Chain[i] = NULL;
        Linear[i] = Empty;
        Quad[i] = Empty;
        Double[i] = Empty;
    }
}
void InsertChain(int data)
{
    int index = Hash1(data);
    Node* swap = new Node;
    swap ->data = data;
    swap ->next = Chain[index];
    Chain[index] = swap;
    cout << "Insertion by Chaining Technique" << index << endl;
}
void InsertLinear(int data)
{
    int index = Hash1(data);
    for (int i = 0; i < Size; i++)
    {
// Here i used the formula given in my lab of Linear and other collision techniques..
        int newIndex = (index + i) % Size;
        if (Linear[newIndex] == Empty || Linear[newIndex] == Deleted)
        {
            Linear[newIndex] = data;
            cout << "Insertion by Linear Probing" << endl;
            return;
        }
    }
    cout << "Hash Table is Full!" << endl;
}
//Here Inserting data using quadratic probing collision technique
void InsertQuad(int data)
{
    int index = Hash1(data);
    for (int i = 0; i < Size; i++)
    {
        int newIndex = (index + i * i) % Size;
        if (Quad[newIndex] == Empty || Quad[newIndex] == Deleted)
        {
            Quad[newIndex] = data;
            cout << "Insertion by Quadratic Probing" << endl;
            return;
        }
    }
    cout << "Hash Table is Full!" << endl;
}
// finally this is the double hashing for which i use double hasking indexs
void InsertDouble(int data)
{
    int index = Hash1(data);
    int step = Hash2(data);
    for (int i = 0; i < Size; i++)
    {
        int newIndex = (index + i * step) % Size;
        if (Double[newIndex] == Empty || Double[newIndex] == Deleted)
        {
            Double[newIndex] = data;
            cout << "Insertion by Double Hashing" << endl;
            return;
        }
    }
    cout << "Hash Table is Full!" << endl;
}
void Display()
{
    for (int i = 0; i < Size; i++)
    {
        cout << i << "      " << Linear[i] << "      " << Quad[i] << "     " << Double[i] << endl;
    }
}
int main()
{
// Intialized all the hash tables firstly
    Initialize_data();
    int choice, data;
    do
    {
        cout << endl;
        cout << "1. Insert" << endl;
        cout << "2. Display" << endl;
        cout << "3. Exit" << endl;
        cin >> choice;
        switch (choice)
        {
        case 1:
            cout << "Enter Data: ";
            cin >> data;
            cout << "1. Chaining" << endl;
            cout << "2. Linear Probing" << endl;
            cout << "3. Quadratic Probing" << endl;
            cout << "4. Double Hashing" << endl;
            int hash_Option;
            cin >> hash_Option;
            switch (hash_Option)
            {
            case 1: {
                InsertChain(data);
                break;
            }
            case 2: {
                InsertLinear(data);
                break;
            }
            case 3: {
                InsertQuad(data);
                break;
            }
            case 4: {
                InsertDouble(data);
                break;
            }
            default:
                cout << "Invalid hash_Option!" << endl;
            }
            break;

        case 2: {
            Display();
            break;
        }
        case 3: {
            cout << "Exit" << endl;
            break;
        }
        default:
            cout << "Invalid Choice!" << endl;
        }
     } while (choice != 3);
    return 0;
}
