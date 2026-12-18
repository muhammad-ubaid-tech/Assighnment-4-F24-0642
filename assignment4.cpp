#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

const string STUDENT_NAME = "Faizan Ahmed";
const string ROLL_NUMBER = "F24-0653";
const int RR = 53, T = 5, U = 3;
const int N = 8 + (RR % 5);

struct Order
{
    string orderID, customerName, restaurant, foodDetails, deliveryAddress;
    int priority;
};

void displayBanner()
{
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    cout << "\n========================================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                  ASSIGNMENT 3\n";
    cout << "========================================================\n";
    cout << "Student Name : " << STUDENT_NAME << endl;
    cout << "Roll Number  : " << ROLL_NUMBER << endl;

    if (localTime != nullptr)
    {
        cout << "Date         : " << put_time(localTime, "%d-%m-%Y") << endl;
        cout << "Time         : " << put_time(localTime, "%I:%M:%S %p") << endl;
    }
    cout << "========================================================\n";
}

void generateOrders(Order orders[])
{
    string names[N] = {"Faizan Ahmed", "Abdul Rehman", "Ali Hassan", "Usman Khan",
        "Hamza Ahmed", "Bilal Shah", "Ahsan Malik", "Zain Abbas",
        "Haris Iqbal", "Saad Hussain", "Daniyal Khan"};

    string restaurants[N] = {"Pizza Palace", "Burger House", "Food Junction",
        "Spice Garden", "KFC", "Pizza Point", "Royal Biryani",
        "Cafe Delight", "Hot and Spicy", "Grill House", "Urban Kitchen"};

    string foods[N] = {"Chicken Pizza", "Zinger Burger", "Chicken Shawarma",
        "Chicken Karahi", "Chicken Burger", "Large Pizza", "Chicken Biryani",
        "Club Sandwich", "Chicken Roll", "BBQ Platter", "Beef Burger"};

    string addresses[N] = {"University Road, Haripur", "Main Bazaar, Haripur",
        "Khalabat Township", "Sarai Saleh, Haripur", "GT Road, Haripur",
        "Panian, Haripur", "Main Bazaar, Haripur", "TIP Housing Society",
        "Darwesh, Haripur", "Khanpur Road, Haripur", "Shah Maqsood, Haripur"};

    for (int k = 1; k <= N; k++)
    {
        int index = k - 1;
        orders[index].orderID = to_string(RR * 100 + k);
        orders[index].customerName = names[index];
        orders[index].restaurant = restaurants[index];
        orders[index].foodDetails = foods[index];
        orders[index].deliveryAddress = addresses[index];
        orders[index].priority = ((k * (U + 2) + T) % 3) + 1;
    }
}

void displayOrder(const Order& order)
{
    cout << "\nOrder ID       : " << order.orderID;
    cout << "\nCustomer       : " << order.customerName;
    cout << "\nRestaurant     : " << order.restaurant;
    cout << "\nFood           : " << order.foodDetails;
    cout << "\nAddress        : " << order.deliveryAddress;
    cout << "\nPriority       : " << order.priority;

    if (order.priority == 1) cout << " (Highest)";
    else if (order.priority == 2) cout << " (Medium)";
    else cout << " (Normal)";

    cout << "\n------------------------------------------\n";
}

class Queue
{
private:
    struct Node
    {
        Order data;
        Node* next;

        Node(const Order& order)
        {
            data = order;
            next = nullptr;
        }
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    Queue()
    {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }

    void enqueue(const Order& order)
    {
        Node* newNode = new Node(order);

        if (isEmpty())
            frontNode = rearNode = newNode;
        else
        {
            rearNode->next = newNode;
            rearNode = newNode;
        }

        count++;
        cout << "Order " << order.orderID << " inserted successfully.\n";
    }

    bool dequeue()
    {
        if (isEmpty())
        {
            cout << "\nQueue Underflow! No orders available to remove.\n";
            return false;
        }

        Node* temp = frontNode;
        cout << "\nServing and removing order:\n";
        displayOrder(temp->data);

        frontNode = frontNode->next;
        delete temp;
        count--;

        if (frontNode == nullptr) rearNode = nullptr;
        return true;
    }

    bool front()
    {
        if (isEmpty())
        {
            cout << "Queue is empty. No front order.\n";
            return false;
        }

        cout << "\nFront Order:\n";
        displayOrder(frontNode->data);
        return true;
    }

    bool rear()
    {
        if (isEmpty())
        {
            cout << "Queue is empty. No rear order.\n";
            return false;
        }

        cout << "\nRear Order:\n";
        displayOrder(rearNode->data);
        return true;
    }

    bool isEmpty() const
    {
        return frontNode == nullptr;
    }

    int size() const
    {
        return count;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "\nQueue is empty.\n";
            return;
        }

        Node* current = frontNode;
        cout << "\n========== COMPLETE QUEUE ==========\n";
        cout << "Current Queue Size: " << count << endl;

        while (current != nullptr)
        {
            displayOrder(current->data);
            current = current->next;
        }

        cout << "====================================\n";
    }

    void displayStatus()
    {
        cout << "\n========== QUEUE STATUS ==========\n";

        if (isEmpty())
        {
            cout << "Front: NULL\nRear : NULL\n";
        }
        else
        {
            cout << "Front: " << frontNode->data.orderID << endl;
            cout << "Rear : " << rearNode->data.orderID << endl;
        }

        cout << "Size : " << count << endl;
        cout << "=================================\n";
    }

    ~Queue()
    {
        while (!isEmpty())
        {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }

        rearNode = nullptr;
        count = 0;
    }
};

void queueDemonstration()
{
    Order orders[N];
    generateOrders(orders);
    Queue orderQueue;

    cout << "\n========================================\n";
    cout << " PART 1: QUEUE USING LINKED LIST\n";
    cout << "========================================\n";

    cout << "\nSTEP 1: ENQUEUE ALL " << N << " ORDERS\n";
    for (int i = 0; i < N; i++)
        orderQueue.enqueue(orders[i]);

    cout << "\nSTEP 2: DISPLAY COMPLETE QUEUE\n";
    orderQueue.display();
    orderQueue.displayStatus();

    cout << "\nSTEP 3: DEQUEUE FIRST THREE ORDERS\n";
    for (int i = 1; i <= 3; i++)
    {
        cout << "\n******** DEQUEUE OPERATION " << i << " ********\n";
        if (orderQueue.dequeue())
            orderQueue.displayStatus();
    }

    cout << "\nSTEP 4: REMAINING QUEUE\n";
    orderQueue.display();

    cout << "\nSTEP 5: EMPTY QUEUE DEMONSTRATION\n";
    Queue emptyQueue;

    cout << "\nAttempting to display an empty queue:\n";
    emptyQueue.display();

    cout << "\nAttempting to dequeue from an empty queue:\n";
    emptyQueue.dequeue();

    cout << "\nAttempting to access front of empty queue:\n";
    emptyQueue.front();

    cout << "\nAttempting to access rear of empty queue:\n";
    emptyQueue.rear();

    cout << "\n========== QUEUE DEMONSTRATION COMPLETE ==========\n";
}

int main()
{
    displayBanner();
    int choice;

    do
    {
        cout << "\n========================================\n";
        cout << "       FOOD DELIVERY MANAGEMENT\n";
        cout << "========================================\n";
        cout << "1. Run Queue Demonstration\n";
        cout << "0. Exit Program\n";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                queueDemonstration();
                break;
            case 0:
                cout << "\nExiting Assignment 3 Program.\n";
                break;
            default:
                cout << "\nInvalid choice. Try again.\n";
        }
    }
    while (choice != 0);

    return 0;
}