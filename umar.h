#pragma once
#include <iostream>
#include <stack>
#include <conio.h>  //for password ***
#include <string>
#include <queue>
#include <unordered_map>
#include <cstring>
#include <list>
using namespace std;


class Promotions {
public:
    static int Tid;
    int id;
    string name;
    int discount;
    int limit;
    Promotions() {
        name = "";
        discount = 0;
        limit = 0;
        id = Tid;
        Tid++;
    }
    Promotions(string n, int d, int l) {
        name = n;
        discount = d;
        limit = l;
        id = Tid;
        Tid++;
    }
    double applyDiscount(int orderCost) {
        double d = (discount * orderCost) / 100;
        d = orderCost - d;
        return d;
    }
    void decreaseLimit() {
        if (limit > 0) {
            limit--;
        }
    }
    bool isExpired() {
        return limit <= 0;
    }

};
int Promotions::Tid = 40000;


class PromotionManager {
    stack<Promotions> promotions;
public:
    //pre population
    PromotionManager() {
        Promotions p1("Holiday Sale", 30, 2);
        Promotions p2("Black Firday", 40, 1);
        promotions.push(p1);
        promotions.push(p2);
    }
    void addPromotion() {
        Promotions p;
        cout << "Enter Promotion name:";
        cin >> p.name;
        do {
            cout << "Enter discount %:";
            cin >> p.discount;
        } while (p.discount < 0 || p.discount>100);
        do {
            cout << "Enter promotion limit:";
            cin >> p.limit;
        } while (p.limit <= 0);

        promotions.push(p);
    }
    void applyPromotion(double& orderCost) {
        if (promotions.empty()) {
            cout << "No promotions available!" << endl;
            return;
        }
        Promotions& cp = promotions.top();
        double discountedPrice = cp.applyDiscount(orderCost);
        cout << "ID:" << cp.id << " Applied " << cp.name << " with discount : "
            << cp.discount << "%" << endl;
        promotions.top().decreaseLimit();
        if (promotions.top().isExpired()) {
            cout << "Promotion " << cp.name << " expired!" << endl;
            promotions.pop();
        }
        orderCost = discountedPrice;
        cout << "Cost After Promotion:" << discountedPrice << endl;
    }
};
class Reviews {
public:
    static int Tid2;
    int id;
    int rating; //1-5
    string description;
    Reviews() {
        rating = 0;
        description = "";
        id = Tid2;
        Tid2++;

    }
    Reviews(int r, string d) {
        rating = r;
        description = d;
        id = Tid2;
        Tid2++;

    }
};
int Reviews::Tid2 = 50000;  // Initializing the static member

class ReviewManager {
    int MAX = 1000;
    Reviews* arrMax;
    static int n1; // Size of arrMax
    Reviews* arrMin;
    static int n2; // Size of arrMin

public:  // Constructor
    ReviewManager() {
        arrMax = new Reviews[MAX];
        arrMin = new Reviews[MAX];
        Reviews r1(3, "good place");
        Reviews r2(1, "bad place");
        arrMax[n1] = r1;
        arrMin[n2] = r2;
        n1++;
        n2++;

    }

private:
    // Insertion in Max Heap
    void heapifyMax(Reviews arr[], int n, int i) {
        int parent = (i - 1) / 2;
        if (parent >= 0) {
            if (arr[i].rating > arr[parent].rating) {
                swap(arr[i], arr[parent]);
                heapifyMax(arr, n, parent);
            }
        }
    }

    // Insert into Max Heap
    void insertNodeMax(Reviews key) {
        n1++;
        arrMax[n1 - 1] = key;
        heapifyMax(arrMax, n1, n1 - 1);
    }

    // Insertion in Min Heap
    void heapifyMin(Reviews arr[], int n, int i) {
        int parent = (i - 1) / 2;
        if (parent >= 0) {
            if (arr[i].rating < arr[parent].rating) {
                swap(arr[i], arr[parent]);
                heapifyMin(arr, n, parent);
            }
        }
    }

    // Insert into Min Heap
    void insertNodeMin(Reviews key) {
        n2++;
        arrMin[n2 - 1] = key;
        heapifyMin(arrMin, n2, n2 - 1);
    }

public:
    // Print Max Heap
    void printGoodReviews() {
        for (int i = 0; i < n1; i++) {
            cout << i + 1 << ") " << arrMax[i].id << " ";
            for (int j = 0; j < arrMax[i].rating; j++) {
                cout << "*";
            }
            cout << " " << arrMax[i].description << endl;
            if (i >= 5) {
                break;
            }
        }
    }

    // Print Min Heap
    void printBadReviews() {
        for (int i = 0; i < n2; i++) {
            cout << i + 1 << ") " << arrMin[i].id << " ";
            for (int j = 0; j < arrMin[i].rating; j++) {
                cout << "*";
            }
            cout << " " << arrMin[i].description << endl;
            if (i >= 5) {
                break;
            }
        }
    }

private:
    // Deletion in Max Heap
    void heapifyDelMax(Reviews arr[], int n, int i) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && arr[l].rating > arr[largest].rating) {
            largest = l;
        }
        if (r < n && arr[r].rating > arr[largest].rating) {
            largest = r;
        }
        if (largest != i) {
            swap(arr[i], arr[largest]);
            heapifyDelMax(arr, n, largest);
        }
    }

    // Delete any element from Max Heap
    void deleteFromMaxHeap(int index) {
        if (index < 0 || index >= n1) return;
        arrMax[index] = arrMax[n1 - 1];  // Replace with last element
        n1--;
        heapifyDelMax(arrMax, n1, index);  // Reheapify
    }

    // Deletion in Min Heap
    void heapifyDelMin(Reviews arr[], int n, int i) {
        int smallest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && arr[l].rating < arr[smallest].rating) {
            smallest = l;
        }
        if (r < n && arr[r].rating < arr[smallest].rating) {
            smallest = r;
        }
        if (smallest != i) {
            swap(arr[i], arr[smallest]);
            heapifyDelMin(arr, n, smallest);
        }
    }

    // Delete any element from Min Heap
    void deleteFromMinHeap(int index) {
        if (index < 0 || index >= n2) return;
        arrMin[index] = arrMin[n2 - 1];  // Replace with last element
        n2--;
        heapifyDelMin(arrMin, n2, index);  // Reheapify
    }

public:
    // Add a review to the appropriate heap
    void PlaceReviewRes(Reviews r) {
        if (r.rating >= 3) {  // Max Heap
            insertNodeMax(r);
        }
        else {  // Min Heap
            insertNodeMin(r);
        }
    }
    Reviews PlaceReview() {
        Reviews r;
        do {
            cout << "Enter Review rating:";
            cin >> r.rating;
        } while (r.rating <= 0 || r.rating >= 6);
        cout << "Enter Review description:";
        cin >> r.description;
        if (r.rating >= 3) {  // Max Heap
            insertNodeMax(r);
        }
        else {  // Min Heap
            insertNodeMin(r);
        }
        return r;
    }

    // Delete from the appropriate heap (based on the user's choice)
    void DeleteReview() {
        int reviewType;
        do {
            cout << "Which review would you like to delete?\n";
            cout << "1. Good Review (rating >= 3)\n";
            cout << "2. Bad Review (rating < 3)\n";
            cout << "Enter your choice (1 or 2): ";
            cin >> reviewType;
        } while (reviewType != 1 && reviewType != 2);

        if (reviewType == 1) {  // Good Reviews (Max Heap)
            printGoodReviews();
            int index;
            cout << "Enter the review number to delete: ";
            cin >> index;
            deleteFromMaxHeap(index - 1);
        }
        else if (reviewType == 2) {  // Bad Reviews (Min Heap)
            printBadReviews();
            int index;
            cout << "Enter the review number to delete: ";
            cin >> index;
            deleteFromMinHeap(index - 1);
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    }

    // Print both heaps
    void printReviews() {

        cout << "Good Reviews (rating >= 3):" << endl;
        printGoodReviews();
        cout << "\nBad Reviews (rating < 3):" << endl;
        printBadReviews();
    }
};

int ReviewManager::n1 = 0;  // Initializing the static member
int ReviewManager::n2 = 0;  // Initializing the static member

class ReviewManagerRes {
    int MAX = 1000;
    Reviews* arrMax;
    static int n1; // Size of arrMax
    Reviews* arrMin;
    static int n2; // Size of arrMin

public:  // Constructor
    ReviewManagerRes() {
        arrMax = new Reviews[MAX];
        arrMin = new Reviews[MAX];
        Reviews r1(3, "good place");
        Reviews r2(1, "bad place");
        arrMax[n1] = r1;
        arrMin[n2] = r2;
        n1++;
        n2++;

    }

private:
    // Insertion in Max Heap
    void heapifyMax(Reviews arr[], int n, int i) {
        int parent = (i - 1) / 2;
        if (parent >= 0) {
            if (arr[i].rating > arr[parent].rating) {
                swap(arr[i], arr[parent]);
                heapifyMax(arr, n, parent);
            }
        }
    }

    // Insert into Max Heap
    void insertNodeMax(Reviews key) {
        n1++;
        arrMax[n1 - 1] = key;
        heapifyMax(arrMax, n1, n1 - 1);
    }

    // Insertion in Min Heap
    void heapifyMin(Reviews arr[], int n, int i) {
        int parent = (i - 1) / 2;
        if (parent >= 0) {
            if (arr[i].rating < arr[parent].rating) {
                swap(arr[i], arr[parent]);
                heapifyMin(arr, n, parent);
            }
        }
    }

    // Insert into Min Heap
    void insertNodeMin(Reviews key) {
        n2++;
        arrMin[n2 - 1] = key;
        heapifyMin(arrMin, n2, n2 - 1);
    }

public:
    // Print Max Heap
    void printGoodReviews() {
        for (int i = 0; i < n1; i++) {
            cout << i + 1 << ") " << arrMax[i].id << " ";
            for (int j = 0; j < arrMax[i].rating; j++) {
                cout << "*";
            }
            cout << " " << arrMax[i].description << endl;
            if (i >= 5) {
                break;
            }
        }
    }

    // Print Min Heap
    void printBadReviews() {
        for (int i = 0; i < n2; i++) {
            cout << i + 1 << ") " << arrMin[i].id << " ";
            for (int j = 0; j < arrMin[i].rating; j++) {
                cout << "*";
            }
            cout << " " << arrMin[i].description << endl;
            if (i >= 5) {
                break;
            }
        }
    }

private:
    // Deletion in Max Heap
    void heapifyDelMax(Reviews arr[], int n, int i) {
        int largest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && arr[l].rating > arr[largest].rating) {
            largest = l;
        }
        if (r < n && arr[r].rating > arr[largest].rating) {
            largest = r;
        }
        if (largest != i) {
            swap(arr[i], arr[largest]);
            heapifyDelMax(arr, n, largest);
        }
    }

    // Delete any element from Max Heap
    void deleteFromMaxHeap(int index) {
        if (index < 0 || index >= n1) return;
        arrMax[index] = arrMax[n1 - 1];  // Replace with last element
        n1--;
        heapifyDelMax(arrMax, n1, index);  // Reheapify
    }

    // Deletion in Min Heap
    void heapifyDelMin(Reviews arr[], int n, int i) {
        int smallest = i;
        int l = 2 * i + 1;
        int r = 2 * i + 2;
        if (l < n && arr[l].rating < arr[smallest].rating) {
            smallest = l;
        }
        if (r < n && arr[r].rating < arr[smallest].rating) {
            smallest = r;
        }
        if (smallest != i) {
            swap(arr[i], arr[smallest]);
            heapifyDelMin(arr, n, smallest);
        }
    }

    // Delete any element from Min Heap
    void deleteFromMinHeap(int index) {
        if (index < 0 || index >= n2) return;
        arrMin[index] = arrMin[n2 - 1];  // Replace with last element
        n2--;
        heapifyDelMin(arrMin, n2, index);  // Reheapify
    }

public:
    // Add a review to the appropriate heap
    void PlaceReviewRes(Reviews r) {
        if (r.rating >= 3) {  // Max Heap
            insertNodeMax(r);
        }
        else {  // Min Heap
            insertNodeMin(r);
        }
    }
    Reviews PlaceReview() {
        Reviews r;
        do {
            cout << "Enter Review rating:";
            cin >> r.rating;
        } while (r.rating <= 0 || r.rating >= 6);
        cout << "Enter Review description:";
        cin >> r.description;
        if (r.rating >= 3) {  // Max Heap
            insertNodeMax(r);
        }
        else {  // Min Heap
            insertNodeMin(r);
        }
        return r;
    }

    // Delete from the appropriate heap (based on the user's choice)
    void DeleteReview() {
        int reviewType;
        do {
            cout << "Which review would you like to delete?\n";
            cout << "1. Good Review (rating >= 3)\n";
            cout << "2. Bad Review (rating < 3)\n";
            cout << "Enter your choice (1 or 2): ";
            cin >> reviewType;
        } while (reviewType != 1 && reviewType != 2);

        if (reviewType == 1) {  // Good Reviews (Max Heap)
            printGoodReviews();
            int index;
            cout << "Enter the review number to delete: ";
            cin >> index;
            deleteFromMaxHeap(index - 1);
        }
        else if (reviewType == 2) {  // Bad Reviews (Min Heap)
            printBadReviews();
            int index;
            cout << "Enter the review number to delete: ";
            cin >> index;
            deleteFromMinHeap(index - 1);
        }
        else {
            cout << "Invalid choice!" << endl;
        }
    }

    // Print both heaps
    void printReviews() {
        cout << "Good Reviews (rating >= 3):" << endl;
        printGoodReviews();
        cout << "\nBad Reviews (rating < 3):" << endl;
        printBadReviews();
    }
};

int ReviewManagerRes::n1 = 0;  // Initializing the static member
int ReviewManagerRes::n2 = 0;  // Initializing the static member
// Structure for a dish (Binary Tree Node)
struct DishNode {
    string name;
    int id;
    string type;
    int price;
    DishNode* left;
    DishNode* right;

    DishNode(string n, int i, int pri, string t)
        : name(n), id(i), price(pri), type(t), left(nullptr), right(nullptr) {
    }
};

// Class for managing a restaurant's menu (BST)
class Menu {
private:
    DishNode* root;
    int dishIdCounter;

    DishNode* addDishHelper(DishNode* root, string name, int price, string type) {
        if (root == nullptr) {
            return new DishNode(name, dishIdCounter++, price, type);
        }
        if (name < root->name) {
            root->left = addDishHelper(root->left, name, price, type);
        }
        else {
            root->right = addDishHelper(root->right, name, price, type);
        }
        return root;
    }

    void printMenuHelper(DishNode* root) {
        if (root != nullptr) {
            printMenuHelper(root->left);
            cout << "ID: " << root->id << ", Name: " << root->name
                << ", Price: " << root->price << ", Type: " << root->type << endl;
            printMenuHelper(root->right);
        }
    }

    DishNode* deleteDishHelper(DishNode* root, string name) {
        if (root == nullptr) return nullptr;

        if (name < root->name) {
            root->left = deleteDishHelper(root->left, name);
        }
        else if (name > root->name) {
            root->right = deleteDishHelper(root->right, name);
        }
        else {
            if (root->left == nullptr) {
                DishNode* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == nullptr) {
                DishNode* temp = root->left;
                delete root;
                return temp;
            }

            DishNode* successor = root->right;
            while (successor->left != nullptr) successor = successor->left;
            root->name = successor->name;
            root->id = successor->id;
            root->price = successor->price;
            root->type = successor->type;
            root->right = deleteDishHelper(root->right, successor->name);
        }
        return root;
    }

public:
    Menu() : root(nullptr), dishIdCounter(20000) {
        addDish("biryani", 1000, "desi");
        addDish("steak", 2000, "western");
    }

    void addDish(string name, int price, string type) {
        root = addDishHelper(root, name, price, type);
        cout << "Dish \"" << name << "\" added to the menu." << endl;
    }

    void deleteDish(string name) {
        root = deleteDishHelper(root, name);
        cout << "Dish \"" << name << "\" removed from the menu." << endl;
    }

    void printMenu() {
        if (root == nullptr) {
            cout << "Menu is empty." << endl;
            return;
        }
        cout << "Menu:" << endl;
        printMenuHelper(root);
    }

    int getPrice(string name) {
        DishNode* current = root;
        while (current != nullptr) {
            if (name == current->name) return current->price;
            current = (name < current->name) ? current->left : current->right;
        }
        return -1; // Dish not found
    }
    void editDish(string dishName) {
        DishNode* current = root;

        // Search for the dish in the BST
        while (current != nullptr && current->name != dishName) {
            current = (dishName < current->name) ? current->left : current->right;
        }

        // If dish not found
        if (current == nullptr) {
            cout << "Dish \"" << dishName << "\" not found!" << endl;
            return;
        }

        // Dish found, present options for editing
        cout << "Editing details for Dish \"" << current->name << "\":\n";

        int choice;
        do {
            cout << "\nWhat would you like to edit?\n";
            cout << "1. Name\n2. Price\n3. Type\n4. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                string newName;
                cout << "Enter new name: ";
                cin.ignore();
                getline(cin, newName);
                current->name = newName;
                cout << "Name updated to \"" << newName << "\".\n";
            }
            else if (choice == 2) {
                int newPrice;
                cout << "Enter new price: ";
                cin >> newPrice;
                current->price = newPrice;
                cout << "Price updated to Rs." << newPrice << ".\n";
            }
            else if (choice == 3) {
                string newType;
                cout << "Enter new type: ";
                cin.ignore();
                getline(cin, newType);
                current->type = newType;
                cout << "Type updated to \"" << newType << "\".\n";
            }
            else if (choice == 4) {
                cout << "Exiting edit menu.\n";
            }
            else {
                cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 4);
    }
};

// Structure for an Order
struct Order {
    int id;
    string dishes[10];
    int dishCount;
    int totalCost;
    string type;
    string customer;
    string employee;
    Order* next;
    string status;
    string location;
    string deliveryStatus;
    Order(int id, const string* dishArray, int dishCount, int totalCost, string type, string customer, string l)
        : id(id), dishCount(dishCount), totalCost(totalCost), type(type), customer(customer), employee(""), next(nullptr) {
        for (int i = 0; i < dishCount; ++i) {
            dishes[i] = dishArray[i];
        }
        status = "pending";
        deliveryStatus = "NOT DELIVERED";
        location = l;

    }
    Order() {
        status = "pending";
        deliveryStatus = "NOT DELIVERED";

    }
};

// Custom Order Queue
class OrderQueue {
private:
    Order* front;
    Order* rear;

public:
    OrderQueue() : front(nullptr), rear(nullptr) {}

    void enqueue(Order* order) {
        if (rear == nullptr) {
            front = rear = order;
        }
        else {
            rear->next = order;
            rear = order;
        }
        order->next = nullptr; // Ensure the new order doesn't point to anything
    }

    Order* dequeue() {
        if (front == nullptr) return nullptr;

        Order* temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;

        return temp;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void viewOrders() {
        if (isEmpty()) {
            cout << "No orders in the queue.\n";
            return;
        }

        Order* current = front;
        cout << "Orders in queue:\n";
        while (current != nullptr) {
            cout << "Order ID: " << current->id << ", Customer: " << current->customer << endl
                << ", Type: " << current->type << ", Total Cost: Rs." << current->totalCost << ", Status:" << current->status << endl;
            current = current->next;
        }
    }
};


//list for tracking processed order
class ProsOrderList {
    string locations1[30] = {
           "F-5", "F-6", "F-7", "F-8", "F-9", "F-10", "F-11", "F-12",
           "G-5", "G-6", "G-7", "G-8", "G-9", "G-10", "G-11", "G-12", "G-13", "G-14",
           "H-8", "H-9", "H-10", "H-11",
           "I-8", "I-9", "I-10", "I-11", "I-12", "I-14", "I-15", "I-16"
    };
public:
    Order* head = nullptr;
    void insert(Order* o) {
        if (o == nullptr) {
            return;
        }
        if (head == nullptr) {
            head = o;
        }
        else {
            Order* curr = head;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            if (curr->id == o->id) {
                return;
            }
            curr->next = o;
        }
    }
    void search(ProsOrderList l) {
        if (head == nullptr || l.head == nullptr) {
            return;
        }

        Order* curr = head;
        Order* curr2 = l.head;

        while (curr2 != nullptr) {
            curr = head; // Reset curr for each iteration of curr2
            while (curr != nullptr) {
                if (curr->id == curr2->id) {
                    curr2->status = "PROCESSED"; // Ensure status is a std::string
                    std::cout << "Order ID " << curr2->id << " processed." << std::endl;
                }
                curr = curr->next;
            }
            curr2 = curr2->next;
        }
        curr = nullptr;
        curr2 = nullptr;
    }
    void search2(ProsOrderList l) {
        if (head == nullptr || l.head == nullptr) {
            return;
        }

        Order* curr = head;
        Order* curr2 = l.head;

        while (curr2 != nullptr) {
            curr = head; // Reset curr for each iteration of curr2
            while (curr != nullptr) {
                if (curr->id == curr2->id) {
                    curr->deliveryStatus = "DELIVERED"; // Ensure status is a std::string
                }
                curr = curr->next;
            }
            curr2 = curr2->next;
        }
        curr = nullptr;
        curr2 = nullptr;
    }
    void print() {

        Order* current = head;
        while (current != nullptr) {
            cout << "Order ID: " << current->id << ", Customer: " << current->customer
                << ", Type: " << current->type << ", Total Cost: Rs." << current->totalCost << ", Status:" << current->status << ", Location:" << current->location << ", DELIVERY STATUS:" << current->deliveryStatus << endl;
            current = current->next;
        }
    }
    void searchAndDelete() {
        Order* curr = head;
        Order* prev = head;
        bool d = false;
        while (curr != nullptr) {
            if (curr->status == "pending") {
                d = true;
                break;
            }
            prev = curr;
            curr = curr->next;
        }

        if (d == true) {
            cout << "anamoly" << endl;
            prev->next = curr->next;

        }
    }
    int size() {
        int s = 0;
        Order* curr = head;
        while (curr != nullptr) {
            s++;
            curr = curr->next;
        }
        return s;
    }
    string getOrder(int x) {
        Order* curr = head;
        for (int i = 0; i < x; i++) {
            curr = curr->next;
        }
        return curr->location;
    }

    int find(int x) {
        Order* curr = head;
        int y = 0;
        while (curr != nullptr) {
            if (locations1[x] == curr->location) {
                break;
            }
            curr = curr->next;
            y++;
        }
        return y;
    }
    int find2(int x) {
        Order* curr = head;
        int y = 0;
        while (curr != nullptr) {
            if (locations1[x] == curr->location) {
                break;
            }
            curr = curr->next;
            y++;
        }
        return curr->id;
    }
    void deleteNode(int x) {
        if (x == 0) {
            Order* temp = head;
            head = head->next;
            delete temp;
            return;
        }
        Order* curr = head;
        Order* prev = head;
        for (int i = 0; i < x; i++) {
            prev = curr;
            curr = curr->next;
        }
        prev->next = curr->next;
        curr->next = nullptr;
        delete curr;

    }
};


// Class for managing restaurant orders

class OrderManager {
private:
    OrderQueue orderQueue;
    int orderIdCounter;
    PromotionManager pm;
public:
    OrderManager() : orderIdCounter(30000) {}


    void addOrderRest(Order* ord) {
        orderQueue.enqueue(ord);

    }
    Order* addOrder(const string* dishes, int dishCount, double totalCost, string type, string customer, string location) {
        pm.applyPromotion(totalCost);
        double extraCost = 0;

        if (type == "Premium") extraCost = 500;
        else if (type == "Express") {
            extraCost += 200;
            extraCost = totalCost * 0.1;
        }
        else if (type == "Normal") {
            extraCost += 100;
            extraCost = totalCost * 0.1;
        }
        totalCost += extraCost;
        Order* newOrder = new Order(orderIdCounter++, dishes, dishCount, totalCost, type, customer, location);
        orderQueue.enqueue(newOrder);
        cout << "Order ID " << newOrder->id << " added with total cost Rs." << newOrder->totalCost << endl;
        return newOrder;
    }

    Order* processOrder(string employeeName) {
        if (orderQueue.isEmpty()) {
            cout << "No orders to process." << endl;
            return nullptr;
        }

        Order* currentOrder = orderQueue.dequeue();
        currentOrder->employee = employeeName;

        cout << "Processing Order ID: " << currentOrder->id << endl;
        cout << "Customer: " << currentOrder->customer << ", Type: " << currentOrder->type
            << ", Total Cost: Rs." << currentOrder->totalCost << ", Processed by: " << currentOrder->employee << endl;

        return currentOrder;
    }

    void viewOrders() {
        orderQueue.viewOrders();
    }
};

// Structure for a restaurant (Doubly Linked List Node)

class Node {
public:
    string name;
    int id;
    string manager;
    string type;
    Menu menu;
    OrderManager orderManager;
    ReviewManagerRes rm;
    Node* next;
    Node* prev;
    string location;
    Node(string name, int id, string manager, string type, string l)
        : name(name), id(id), manager(manager), type(type), next(nullptr), prev(nullptr) {
        Reviews r(3, "yooo");
        location = l;
        rm.PlaceReviewRes(r);
    }
};

// Class for managing the list of restaurants
class RestaurantList {
private:
    Node* head;
    int restaurantIdCounter;


public:

    RestaurantList() : head(nullptr), restaurantIdCounter(10000) {
        addRestaurant("TheBear", "Carmy Berzatto", "Italian", "G-13");
        addRestaurant("Res", "John", "Desi", "G-10");
    }
    void OrderRes(Order* ord, string n) {
        Node* p = getRestaurantByName(n);
        p->orderManager.addOrderRest(ord);


    }
    void addRestaurant(string name, string manager, string type, string location) {

        int newId = restaurantIdCounter++;
        Node* newnode = new Node(name, newId, manager, type, location);

        if (head == nullptr) {
            head = newnode;
        }
        else {
            Node* p = head;
            while (p->next != nullptr) {
                p = p->next;
            }
            p->next = newnode;
            newnode->prev = p;
        }
        cout << "Restaurant \"" << name << "\" added with ID: " << newId << endl;
    }
    void editRestaurant(string restaurantName) {
        Node* restaurant = getRestaurantByName(restaurantName);
        if (restaurant == nullptr) {
            cout << "Restaurant not found!" << endl;
            return;
        }

        cout << "Editing details for Restaurant \"" << restaurant->name << "\":\n";

        int choice;
        do {
            cout << "\nWhat would you like to edit?\n";
            cout << "1. Name\n2. Manager\n3. Type\n4. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                string newName;
                cout << "Enter new name: ";
                cin.ignore();
                getline(cin, newName);
                restaurant->name = newName;
                cout << "Name updated to \"" << newName << "\".\n";
            }
            else if (choice == 2) {
                string newManager;
                cout << "Enter new manager: ";
                cin.ignore();
                getline(cin, newManager);
                restaurant->manager = newManager;
                cout << "Manager updated to \"" << newManager << "\".\n";
            }
            else if (choice == 3) {
                string newType;
                cout << "Enter new type: ";
                cin.ignore();
                getline(cin, newType);
                restaurant->type = newType;
                cout << "Type updated to \"" << newType << "\".\n";
            }
            else if (choice == 4) {
                cout << "Exiting edit menu.\n";
            }
            else {
                cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 4);
    }

    Node* getRestaurantByName(string restaurantName) {
        Node* p = head;
        while (p != nullptr) {
            if (p->name == restaurantName) {
                return p;
            }
            p = p->next;
        }
        return nullptr; // Restaurant not found
    }

    void addReview(Reviews r) {
        string s;
        cout << "Enter Resturant Name:";
        cin >> s;
        Node* p = getRestaurantByName(s);
        if (p != nullptr) {
            p->rm.PlaceReviewRes(r);
        }
    }
    void printReviews() {
        string s;
        cout << "Enter Resturant Name:";
        cin >> s;
        Node* p = getRestaurantByName(s);
        if (p != nullptr) {
            p->rm.printReviews();
        }
    }
    void printReviews(string s) {
        Node* p = getRestaurantByName(s);
        if (p != nullptr) {
            p->rm.printReviews();
        }
    }
    void printOrders(string restaurantName) {
        Node* p = NULL;
        p = getRestaurantByName(restaurantName);
        p->orderManager.viewOrders();
    }
    void viewOrders(string restaurantName) {
        Node* restaurant = getRestaurantByName(restaurantName);
        if (restaurant == nullptr) {
            cout << "Restaurant not found!" << endl;
            return;
        }
        restaurant->orderManager.viewOrders();
    }
    void manageMenuCus(string restaurantName) {
        Node* p = head;
        while (p != nullptr && p->name != restaurantName) {
            p = p->next;
        }

        if (p == nullptr) {
            cout << "Restaurant not found!" << endl;
            return;
        }

        cout << "\nManaging Menu for \"" << p->name << "\":\n";
        p->menu.printMenu();
    }
    Order* manageOrders(string restaurantName, string cus) {
        Node* p = head;
        while (p != nullptr && p->name != restaurantName) {
            p = p->next;
        }

        if (p == nullptr) {
            cout << "Restaurant not found!" << endl;
            return nullptr;
        }

        int choice;
        string locations[] = {
        "F-5", "F-6", "F-7", "F-8", "F-9", "F-10", "F-11", "F-12",
        "G-5", "G-6", "G-7", "G-8", "G-9", "G-10", "G-11", "G-12", "G-13", "G-14",
        "H-8", "H-9", "H-10", "H-11",
        "I-8", "I-9", "I-10", "I-11", "I-12", "I-14", "I-15", "I-16"
        };
        int size = 30;
        do {
            cout << "\nManaging Orders for \"" << p->name << "\":\n";
            cout << "1. Add Order\n3. Exit\n";
            cout << "Enter your choice: ";
            cin >> choice;

            if (choice == 1) {
                string dishes[10];
                int dishCount = 0;
                string dishName, type;
                int totalCost = 0;
                string location;


                do {
                    cout << "Enter order type (Premium/Express/Normal): ";
                    cin >> type;
                } while (type != "Premium" && type != "Express" && type != "Normal");

                cout << "Enter dish names (type \"done\" to finish):\n";
                while (true) {
                    cin >> dishName;
                    if (dishName == "done") break;
                    int price = p->menu.getPrice(dishName);
                    if (price != -1) {
                        if (dishCount < 10) {
                            dishes[dishCount++] = dishName;
                            totalCost += price;
                        }
                        else {
                            cout << "Cannot add more than 10 dishes to an order!" << endl;
                        }
                    }
                    else {
                        cout << "Dish \"" << dishName << "\" not found in the menu!" << endl;
                    }
                }
                bool found = false;
                for (int i = 0; i < size; i++) {
                    cout << i << ") " << locations[i] << endl;
                }
                do {
                    found = false;
                    cout << "Enter Your Location:";
                    cin >> location;
                    for (int i = 0; i < size; i++) {
                        if (locations[i] == location);
                        found = true;
                    }
                } while (!found);
                location = locations[stoi(location)];
                Order* newOrder = p->orderManager.addOrder(dishes, dishCount, totalCost, type, cus, location);
                return newOrder;
            }
            else if (choice == 2) {
                string employeeName;
                cout << "Enter employee name: ";
                cin >> employeeName;
                p->orderManager.processOrder(employeeName);

            }
        } while (choice != 3);
    }
    void printRestaurants() {
        Node* p = head;
        while (p != nullptr) {
            cout << "ID: " << p->id << ", Name: " << p->name << ", Manager: " << p->manager
                << ", Type: " << p->type << endl;
            p = p->next;
        }
    }
    void deleteRestaurant(string restaurantName) {
        Node* p = head;

        // Search for the restaurant
        while (p != nullptr && p->name != restaurantName) {
            p = p->next;
        }

        // If restaurant not found
        if (p == nullptr) {
            cout << "Restaurant \"" << restaurantName << "\" not found!" << endl;
            return;
        }

        // Remove the node from the linked list
        if (p->prev != nullptr) {
            p->prev->next = p->next;
        }
        else {
            head = p->next; // If deleting the head node
        }

        if (p->next != nullptr) {
            p->next->prev = p->prev;
        }

        cout << "Restaurant \"" << restaurantName << "\" deleted successfully." << endl;

        // Deallocate the memory
        delete p;
    }
};


class CustomerNode {
    static int Tid3;
public:
    int id;
    string name, email, password, location;
    CustomerNode* next;
    ReviewManager rm;
    RestaurantList rl;
    ProsOrderList ol;
    CustomerNode() {
        name = "";
        email = "";
        password = "";
        location = "";
        id = Tid3;
        Tid3++;
        next = NULL;
    }
    CustomerNode(string n, string e, string p) {
        name = n;
        email = e;
        password = p;
        id = Tid3;
        Tid3++;
        next = NULL;
    }


};
int CustomerNode::Tid3 = 60000;

class LinkedList {
    CustomerNode* head = NULL;
public:
    void insert(CustomerNode* cus) {
        if (head == NULL) {
            head = cus;
        }
        else {
            CustomerNode* curr = head;
            while (curr->next != NULL) {
                curr = curr->next;
            }
            curr->next = cus;
        }
        cus->next = NULL;
    }
    int size() {
        CustomerNode* curr = head;
        int s = 0;
        while (curr != NULL) {
            curr = curr->next;
            s++;
        }
        return s;
    }
    CustomerNode* search(int key) {
        CustomerNode* curr = head;
        while (curr != NULL) {
            if (curr->id == key) {
                return curr;
            }
            curr = curr->next;
        }
        return NULL;
    }
    bool seachEmail(string em) {
        CustomerNode* curr = head;
        while (curr != NULL) {
            if (curr->email == em) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }
    CustomerNode* seacrhEmailRet(string em) {
        CustomerNode* curr = head;
        while (curr != NULL) {
            if (curr->email == em) {
                return curr;
            }
            curr = curr->next;
        }
        return NULL;
    }
    bool seachPassword(string pass) {
        CustomerNode* curr = head;
        while (curr != NULL) {
            if (curr->password == pass) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }
    void print() {
        CustomerNode* curr = head;
        while (curr != NULL) {
            cout << curr->id << "," << curr->name << "," << curr->email << "->";
            curr = curr->next;
        }
        cout << "NULL" << endl;
    }
};

class CustomerManager {
    static const int hashGroups = 10;
    LinkedList table[hashGroups];
public:
    //pre populating with some customers
    CustomerManager() {
        CustomerNode* cus1 = new CustomerNode("faiz", "faizGamer@gmail.com", "Faiz123!");
        CustomerNode* cus2 = new CustomerNode("Azfaar", "Azfaar12@hotmail.com", "Azfaar123!");
        CustomerNode* cus3 = new CustomerNode("umar", "a", "Umar123!");
        insertCustomer(cus1);
        insertCustomer(cus2);
        insertCustomer(cus3);
    }
private:

    //hash function to stay within bounds
    int hashFunction(int key) {
        int y = key % hashGroups;
        return y;
    }
    //insert customer to the appropiate linked list
    void insertCustomer(CustomerNode* cus) {
        int key = cus->id;
        key = hashFunction(key);
        table[key].insert(cus);
    }
    void searchForCustomer(int key) {
        int key2 = hashFunction(key);
        CustomerNode* cus = table[key2].search(key);
        cout << "---CUSTOMER INFORMATION---" << endl;
        cout << "NAME:" << cus->name << " EMAIL:" << cus->email << endl;
    }
    //validify password with all the constraints
    bool validPassword(const string& password) {
        if (password.length() < 8 || password.length() > 12) {
            return false;
        }
        bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
        string specialChars = "!@#$%^&*()-_=+[{]}|;:'\",<.>/?";
        for (char c : password) {
            if (isupper(c)) {
                hasUpper = true;
            }
            else if (islower(c)) {
                hasLower = true;
            }
            else if (isdigit(c)) {
                hasDigit = true;
            }
            else if (specialChars.find(c) != string::npos) {
                hasSpecial = true;
            }
        }
        return hasUpper && hasLower && hasDigit && hasSpecial;
    }

    void printGroup(int key) {
        key = hashFunction(key);
        table[key].print();
    }
    void printAll() {
        for (int i = 0; i < hashGroups; i++) {
            cout << "GROUP" << i + 1 << endl;
            table[i].print();
            cout << endl;
        }
    }
public:

    //function to sign up
    void signup() {
        cout << "---SIGN UP---" << endl;
        string email, password, name, pass2;
        cout << "Enter You're Name:";
        cin >> name;
        bool emailExists = true;
        while (emailExists) {
            emailExists = false;
            cout << "Enter email:";
            cin >> email;
            for (int i = 0; i < hashGroups; i++) {
                if (table[i].seachEmail(email)) {
                    cout << "Email already exists!" << endl;
                    emailExists = true;
                }
            }
        }
        do {
            cout << "Enter password (Passwords must contain a capital letter, a small letter, number, special character and mush have the minimum length of 8. (Passwords cannot be longer than 12 characters. Example password, DStruct*87!).):";
            cin >> password;
        } while (!validPassword(password));
        do {
            cout << "Confirm Your'e password:";
            cin >> pass2;
        } while (password != pass2);
        CustomerNode* cus = new CustomerNode(name, email, password);
        insertCustomer(cus);
        printAll();
    }
    //function to log in
    CustomerNode* login() {
        cout << "---LOG IN---" << endl;
        CustomerNode* cus = NULL;
        string email, password;
        bool emailExists = false;
        while (!emailExists) {
            emailExists = false;
            cout << "Enter email:";
            cin >> email;
            for (int i = 0; i < hashGroups; i++) {
                if (table[i].seachEmail(email)) {
                    cus = table[i].seacrhEmailRet(email);
                    cout << "Email exists!" << endl;
                    emailExists = true;
                }
            }
            if (!emailExists) {
                cout << "Email Does'nt Exist!" << endl;
            }
        }

        do {
            cout << "Enter password: ";
            password = "";
            cin >> password;
            //char ch;
            //while (true) {
            //    ch = _getch();  // Windows-only function to capture char input without echoing
            //    if (ch == '\r')  // Enter key (end of input)
            //        break;
            //    else if (ch == '\b') {  // Backspace key
            //        if (!password.empty()) {
            //            password.pop_back();
            //            cout << "\b \b";  // Remove the last '*' character from the console
            //        }
            //    }
            //    else {
            //        password.push_back(ch);
            //        cout << "";  // Display '' instead of the actual character
            //    }
            //}
            //cout << endl;
        } while (!validPassword(password));

        if (cus->password == password) {
            cout << "Password Matches With Email!" << endl;
            cout << "Successful login" << endl;

        }
        else {
            cout << "Password Doesnt Match With Email!" << endl;
            return NULL;

        }
        cout << cus->id << "," << cus->name << "," << cus->email << endl;
        return cus;
    }
    void resetPassword() {
        cout << "---RESET PASSWORD---" << endl;
        CustomerNode* cus = NULL;
        string email, password, newPass;
        int index = 0;
        bool emailExists = false;
        while (!emailExists) {
            emailExists = false;
            cout << "Enter email:";
            cin >> email;
            for (int i = 0; i < hashGroups; i++) {
                if (table[i].seachEmail(email)) {
                    cus = table[i].seacrhEmailRet(email);
                    cout << "Email exists!" << endl;
                    emailExists = true;
                }
            }
            if (!emailExists) {
                cout << "Email Does'nt Exist!" << endl;
            }
            index++;
        }

        do {
            cout << "Enter Password:";
            cin >> password;
        } while (!validPassword(password));
        if (cus->password == password) {
            cout << "Password Matches With Email!" << endl;

        }
        else {
            cout << "Password Doesnt Match With Email!" << endl;
            return;

        }
        do {
            cout << "Enter New Password:";
            cin >> newPass;
        } while (!validPassword(newPass));
        cus->password = newPass;
        cout << "New Password Successfully Reset!" << endl;
        printAll();
    }
    void editName() {
        cout << "---EDIT NAME---" << endl;
        CustomerNode* cus = NULL;
        string email, password, newName;
        int index = 0;
        bool emailExists = false;
        while (!emailExists) {
            emailExists = false;
            cout << "Enter email:";
            cin >> email;
            for (int i = 0; i < hashGroups; i++) {
                if (table[i].seachEmail(email)) {
                    cus = table[i].seacrhEmailRet(email);
                    cout << "Email exists!" << endl;
                    emailExists = true;
                }
            }
            if (!emailExists) {
                cout << "Email Does'nt Exist!" << endl;
            }
            index++;
        }

        do {
            cout << "Enter Password:";
            cin >> password;
        } while (!validPassword(password));
        if (cus->password == password) {
            cout << "Password Matches With Email!" << endl;
        }
        else {
            cout << "Password Doesnt Match With Email!" << endl;
            return;

        }

        cout << "Enter New Name:";
        cin >> newName;
        cus->name = newName;
        cout << "Name Successfully Edited!" << endl;
        printAll();
    }

};


//----------------------------------------------EMPLOYEE HANDLING------------------------------------
class EmployeeNode {
    static int Tid4;
public:
    int id, type;
    string name, email, password;
    EmployeeNode* next;
    ReviewManagerRes rm;
    Node* res;
    EmployeeNode() {
        name = "";
        email = "";
        password = "";
        id = Tid4;
        Tid4++;
        next = NULL;

    }
    EmployeeNode(string n, string e, string p, Node* r, int t) {
        name = n;
        email = e;
        password = p;
        id = Tid4;
        Tid4++;
        next = NULL;
        res = r;
        type = t;
    }

};
int EmployeeNode::Tid4 = 70000;
//EMPLOYEE LINKED LIST
class LinkedList2 {
    EmployeeNode* head = NULL;
public:

    void insert(EmployeeNode* cus) {
        if (head == NULL) {
            head = cus;
        }
        else {
            EmployeeNode* curr = head;
            while (curr->next != NULL) {
                curr = curr->next;
            }
            curr->next = cus;
        }
        cus->next = NULL;
    }
    int size() {
        EmployeeNode* curr = head;
        int s = 0;
        while (curr != NULL) {
            curr = curr->next;
            s++;
        }
        return s;
    }
    EmployeeNode* search(int key) {
        EmployeeNode* curr = head;
        while (curr != NULL) {
            if (curr->id == key) {
                return curr;
            }
            curr = curr->next;
        }
        return NULL;
    }
    bool seachEmail(string em) {
        EmployeeNode* curr = head;
        while (curr != NULL) {
            if (curr->email == em) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }
    EmployeeNode* seacrhEmailRet(string em) {
        EmployeeNode* curr = head;
        while (curr != NULL) {
            if (curr->email == em) {
                return curr;
            }
            curr = curr->next;
        }
        return NULL;
    }
    bool seachPassword(string pass) {
        EmployeeNode* curr = head;
        while (curr != NULL) {
            if (curr->password == pass) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }
    void print() {
        EmployeeNode* curr = head;
        while (curr != NULL) {
            cout << curr->id << "," << curr->name << "," << curr->email << "->";
            curr = curr->next;
        }
        cout << "NULL" << endl;
    }
};

class EmployeeManager {
    static const int hashGroups = 10;
    LinkedList2 table[hashGroups];
public:
    //pre populating with some customers
    EmployeeManager() {

    }
private:

    //hash function to stay within bounds
    int hashFunction(int key) {
        int y = key % hashGroups;
        return y;
    }
    //insert customer to the appropiate linked list
public:
    void insertEmployee(EmployeeNode* cus) {
        int key = cus->id;
        key = hashFunction(key);
        table[key].insert(cus);
    }
private:
    void searchForEmployee(int key) {
        int key2 = hashFunction(key);
        EmployeeNode* cus = table[key2].search(key);
        cout << "---CUSTOMER INFORMATION---" << endl;
        cout << "NAME:" << cus->name << " EMAIL:" << cus->email << endl;
    }
    //validify password with all the constraints
    bool validPassword(const string& password) {
        if (password.length() < 8 || password.length() > 12) {
            return false;
        }
        bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;
        string specialChars = "!@#$%^&*()-_=+[{]}|;:'\",<.>/?";
        for (char c : password) {
            if (isupper(c)) {
                hasUpper = true;
            }
            else if (islower(c)) {
                hasLower = true;
            }
            else if (isdigit(c)) {
                hasDigit = true;
            }
            else if (specialChars.find(c) != string::npos) {
                hasSpecial = true;
            }
        }
        return hasUpper && hasLower && hasDigit && hasSpecial;
    }

    void printGroup(int key) {
        key = hashFunction(key);
        table[key].print();
    }
    void printAll() {
        for (int i = 0; i < hashGroups; i++) {
            cout << "GROUP" << i + 1 << endl;
            table[i].print();
            cout << endl;
        }
    }
public:


    //function to log in
    EmployeeNode* login() {
        cout << "---EMPLOYEE LOG IN---" << endl;
        EmployeeNode* cus = NULL;
        string email, password;
        bool emailExists = false;
        while (!emailExists) {
            emailExists = false;
            cout << "Enter email:";
            cin >> email;
            for (int i = 0; i < hashGroups; i++) {
                if (table[i].seachEmail(email)) {
                    cus = table[i].seacrhEmailRet(email);
                    cout << "Email exists!" << endl;
                    emailExists = true;
                }
            }
            if (!emailExists) {
                cout << "Email Does'nt Exist!" << endl;
            }
        }

        do {
            cout << "Enter password: ";
            password = "";
            cin >> password;
            //char ch;
            //while (true) {
            //    ch = _getch();  // Windows-only function to capture char input without echoing
            //    if (ch == '\r')  // Enter key (end of input)
            //        break;
            //    else if (ch == '\b') {  // Backspace key
            //        if (!password.empty()) {
            //            password.pop_back();
            //            cout << "\b \b";  // Remove the last '*' character from the console
            //        }
            //    }
            //    else {
            //        password.push_back(ch);
            //        cout << "";  // Display '' instead of the actual character
            //    }
            //}
            //cout << endl;
        } while (!validPassword(password));

        if (cus->password == password) {
            cout << "Password Matches With Email!" << endl;
            cout << "Successful login" << endl;

        }
        else {
            cout << "Password Doesnt Match With Email!" << endl;
            return NULL;

        }
        cout << cus->id << "," << cus->name << "," << cus->email << "," << "Restaurant Location:" << cus->res->location;
        if (cus->type == 1) {
            cout << "Normal Employee" << endl;
        }
        else {
            cout << "Delivery Employee" << endl;
        }
        return cus;
    }
    void resetPassword() {
        cout << "---RESET PASSWORD---" << endl;
        EmployeeNode* cus = NULL;
        string email, password, newPass;
        int index = 0;
        bool emailExists = false;
        while (!emailExists) {
            emailExists = false;
            cout << "Enter email:";
            cin >> email;
            for (int i = 0; i < hashGroups; i++) {
                if (table[i].seachEmail(email)) {
                    cus = table[i].seacrhEmailRet(email);
                    cout << "Email exists!" << endl;
                    emailExists = true;
                }
            }
            if (!emailExists) {
                cout << "Email Does'nt Exist!" << endl;
            }
            index++;
        }

        do {
            cout << "Enter Password:";
            cin >> password;
        } while (!validPassword(password));
        if (cus->password == password) {
            cout << "Password Matches With Email!" << endl;

        }
        else {
            cout << "Password Doesnt Match With Email!" << endl;
            return;

        }
        do {
            cout << "Enter New Password:";
            cin >> newPass;
        } while (!validPassword(newPass));
        cus->password = newPass;
        cout << "New Password Successfully Reset!" << endl;
        printAll();
    }
    void editName() {
        cout << "---EDIT NAME---" << endl;
        EmployeeNode* cus = NULL;
        string email, password, newName;
        int index = 0;
        bool emailExists = false;
        while (!emailExists) {
            emailExists = false;
            cout << "Enter email:";
            cin >> email;
            for (int i = 0; i < hashGroups; i++) {
                if (table[i].seachEmail(email)) {
                    cus = table[i].seacrhEmailRet(email);
                    cout << "Email exists!" << endl;
                    emailExists = true;
                }
            }
            if (!emailExists) {
                cout << "Email Does'nt Exist!" << endl;
            }
            index++;
        }

        do {
            cout << "Enter Password:";
            cin >> password;
        } while (!validPassword(password));
        if (cus->password == password) {
            cout << "Password Matches With Email!" << endl;
        }
        else {
            cout << "Password Doesnt Match With Email!" << endl;
            return;

        }

        cout << "Enter New Name:";
        cin >> newName;
        cus->name = newName;
        cout << "Name Successfully Edited!" << endl;
        printAll();
    }

};
class Graph {

    int cost[100][100], n = 30;
    string locations1[30] = {
           "F-5", "F-6", "F-7", "F-8", "F-9", "F-10", "F-11", "F-12",
           "G-5", "G-6", "G-7", "G-8", "G-9", "G-10", "G-11", "G-12", "G-13", "G-14",
           "H-8", "H-9", "H-10", "H-11",
           "I-8", "I-9", "I-10", "I-11", "I-12", "I-14", "I-15", "I-16"
    };
public:
    Graph() {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i == j) {
                    cost[i][j] = 0;
                }
                else {
                    cost[i][j] = 9999;
                }
            }
        }
        cost[7][9] = cost[9][7] = 12;
        cost[15][19] = cost[19][15] = 8;
        cost[11][7] = cost[7][11] = 7;
        cost[4][22] = cost[22][4] = 11;
        cost[9][4] = cost[4][9] = 6;
        cost[18][24] = cost[24][18] = 2;
        cost[6][19] = cost[19][6] = 5;
        cost[0][3] = cost[3][0] = 15;
        cost[25][23] = cost[23][25] = 7;
        cost[7][1] = cost[1][7] = 13;
        cost[21][10] = cost[10][27] = 1;
        cost[28][15] = cost[15][28] = 3;
        cost[26][18] = cost[15][28] = 9;
        cost[27][9] = cost[9][27] = 2;
        cost[26][23] = cost[23][26] = 8;
        cost[7][29] = cost[29][7] = 10;
        cost[26][18] = cost[18][26] = 9;
        cost[7][29] = cost[29][7] = 10;
        cost[27][14] = cost[14][27] = 1;
        cost[2][12] = cost[12][2] = 15;
        cost[23][20] = cost[20][23] = 4;
        cost[29][17] = cost[17][29] = 2;
        cost[1][28] = cost[28][1] = 8;
        cost[7][29] = cost[29][7] = 13;
        cost[4][21] = cost[21][4] = 10;
        cost[20][24] = cost[24][20] = 5;
        cost[17][15] = cost[15][17] = 14;
        cost[21][16] = cost[16][21] = 1;
        cost[26][28] = cost[28][26] = 6;
        cost[4][13] = cost[13][4] = 3;
        cost[0][5] = cost[5][0] = 2;
        cost[12][17] = cost[17][12] = 12;
        cost[23][6] = cost[6][23] = 14;
        cost[29][2] = cost[2][29] = 5;
        cost[4][25] = cost[25][4] = 8;
        cost[19][10] = cost[10][19] = 2;
        cost[22][14] = cost[14][22] = 10;
        cost[21][26] = cost[26][21] = 9;
        cost[15][3] = cost[3][15] = 4;
        cost[5][2] = cost[2][5] = 6;
        cost[0][29] = cost[29][0] = 7;
        cost[18][29] = cost[29][18] = 13;
        cost[19][11] = cost[11][19] = 6;
        cost[25][3] = cost[3][25] = 4;
        cost[26][15] = cost[15][26] = 15;
        cost[1][23] = cost[1][23] = 3;
        cost[27][26] = cost[26][27] = 8;
        cost[6][8] = cost[8][6] = 1;
        cost[11][23] = cost[23][11] = 5;
        cost[18][8] = cost[8][18] = 11;
        cost[5][6] = cost[6][5] = 6;
        cost[13][7] = cost[7][13] = 5;
        cost[12][21] = cost[21][12] = 7;
        cost[19][4] = cost[4][19] = 11;
        cost[7][0] = cost[0][7] = 2;
        cost[1][26] = cost[26][1] = 9;
        cost[28][7] = cost[7][28] = 14;
        cost[8][27] = cost[27][8] = 12;
        cost[4][9] = cost[9][4] = 15;
        cost[28][4] = cost[4][28] = 7;
        cost[11][10] = cost[10][11] = 2;
        cost[7][1] = cost[7][1] = 14;
        cost[19][22] = cost[22][19] = 3;
        cost[13][6] = cost[6][13] = 1;
        cost[22][28] = cost[28][22] = 2;
        cost[4][29] = cost[29][4] = 9;
        cost[19][24] = cost[24][19] = 3;
        cost[18][14] = cost[14][18] = 6;
        cost[21][15] = cost[15][21] = 4;
        cost[23][15] = cost[15][23] = 7;
        cost[22][11] = cost[11][22] = 10;
        cost[20][22] = cost[22][20] = 5;
        cost[15][25] = cost[25][15] = 12;
        cost[24][0] = cost[0][24] = 15;
        cost[5][13] = cost[13][5] = 13;
        cost[1][7] = cost[7][1] = 1;
        cost[27][21] = cost[21][27] = 2;
        cost[14][5] = cost[5][14] = 5;
        cost[24][29] = cost[29][24] = 14;
        cost[5][0] = cost[0][5] = 3;
        cost[7][3] = cost[3][7] = 6;
        cost[3][1] = cost[1][3] = 7;
        cost[12][6] = cost[6][12] = 11;
        cost[1][19] = cost[19][1] = 12;
        cost[3][12] = cost[12][3] = 4;
        cost[7][21] = cost[21][7] = 3;
        cost[21][28] = cost[28][21] = 5;
        cost[26][17] = cost[17][26] = 8;
        cost[9][4] = cost[4][9] = 10;
        cost[23][14] = cost[14][23] = 9;
    }
private:
    int getMin(int dist[], bool visited[]) {
        int key = 0;
        int min = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < min) {
                min = dist[i];
                key = i;
            }
        }
        return key;
    }

    void display(int dist[], int par[], int sr, int de, ProsOrderList orders) {
        int i = de;
        int temp = par[i];
        cout << "(ID:" << orders.find2(i) << ") ";
        cout << locations1[i] << " <- ";
        while (temp != -1)
        {
            cout << locations1[temp] << " <- ";
            temp = par[temp];
        }
        cout << "START";
        cout << endl;
        cout << "::::Distance = " << dist[i];
        cout << endl;


    }
    int intitalShortest(int dist[], int par[], int sr, int de) {
        int i = de;
        int temp = par[i];
        while (temp != -1)
        {
            temp = par[temp];
        }
        return dist[i];

    }

    void dijkstra(int src, int dest, ProsOrderList orders) {
        int par[100], dist[100];
        bool visited[100] = { 0 };
        fill(dist, dist + n, INT_MAX);

        dist[src] = 0;
        par[src] = -1;

        for (int g = 0; g < n - 1; g++) {
            int u = getMin(dist, visited);
            visited[u] = true;
            for (int v = 0; v < n; v++) {
                if (!visited[v] && (dist[u] + cost[u][v]) < dist[v] && cost[u][v] != 9999)
                {
                    par[v] = u;
                    dist[v] = dist[u] + cost[u][v];
                }
            }
        }

        display(dist, par, src, dest, orders);
    }
    int dijkstra2(int src, int dest) {
        int par[100], dist[100];
        bool visited[100] = { 0 };
        fill(dist, dist + n, INT_MAX);

        dist[src] = 0;
        par[src] = -1;

        for (int g = 0; g < n - 1; g++) {
            int u = getMin(dist, visited);
            visited[u] = true;
            for (int v = 0; v < n; v++) {
                if (!visited[v] && (dist[u] + cost[u][v]) < dist[v] && cost[u][v] != 9999)
                {
                    par[v] = u;
                    dist[v] = dist[u] + cost[u][v];
                }
            }
        }

        return intitalShortest(dist, par, src, dest);
    }
    int convert(string s) {
        for (int i = 0; i < n; i++) {
            if (locations1[i] == s) {
                return i;
            }
        }
    }
    //get minimum location first
    //get the path from source to min and delete min
    //get next min location 
    string min(ProsOrderList orders, string ResLocation) {
        int min = dijkstra2(convert(ResLocation), convert(orders.getOrder(0)));
        int minNode = 0;
        for (int i = 0; i < orders.size(); i++) {
            //cout << dijkstra2(convert(ResLocation), convert(orders.getOrder(i))) << endl;
            if (dijkstra2(convert(ResLocation), convert(orders.getOrder(i))) < min) {
                min = dijkstra2(convert(ResLocation), convert(orders.getOrder(i)));
                minNode = i;
            }
        }
        return orders.getOrder(minNode);
    }
public:
    void delivery(ProsOrderList orders, string ResLocation) {
        string src = ResLocation;
        string m = "";
        int s = orders.size();
        for (int i = 0; i < s; i++) {
            m = min(orders, src);
            dijkstra(convert(src), convert(m), orders);
            src = m;
            orders.deleteNode(orders.find(convert(m)));
        }
    }


};

//int main(void) {
//
//    int OrderA = 2; //F7
//    int OrderB = 14; //G11
//    int src, des;
//    src = 3;//F8
//    des = 6;
//    if (dijkstra2(src, OrderA) < dijkstra2(src, OrderB)) {
//        cout << 1 << endl;
//        dijkstra(3, OrderA);
//        // dijkstra(OrderA, OrderB);
//
//    }
//    else {
//        cout << 2 << endl;
//
//        dijkstra(src, OrderB);
//        dijkstra(OrderB, OrderA);
//    }
//}