#include<iostream> 
using namespace std; 
  
class Node { 
public: 
    int data; 
    Node* next; 
     
    Node(int val) { 
        data = val; 
        next = NULL; 
    } 
}; 
  
class Queue { 
    Node* front; 
    Node* rear; 
     
public: 
    Queue() { 
        front = rear = NULL; 
    } 
     
    bool isEmpty() { 
        return front == NULL; 
    } 
     
    void enqueue(int val) { 
        Node* newNode = new Node(val); 
        if(isEmpty()) { 
            front = rear = newNode; 
            return; 
        } 
        rear->next = newNode; 
        rear = newNode; 
    } 
     
    int dequeue() { 
        if(isEmpty()) { 
            cout << "Queue Underflow" << endl; 
            return -1; 
        } 
        int value = front->data; 
        Node* temp = front; 
        front = front->next; 
        delete temp; 
        return value; 
    } 
     
    int Front() { 
        if(isEmpty()) { 
            cout << "Queue is Empty" << endl; 
            return -1; 
        } 
        return front->data; 
    } 
     
    void display() { 
        if(isEmpty()) { 
            cout << "Queue is Empty" << endl; 
            return; 
        } 
        Node* temp = front; 
        while(temp != NULL) { 
            cout << temp->data << " "; 
            temp = temp->next; 
        } 
        cout << endl; 
    } 
     
    ~Queue() { 
        while(front != NULL) { 
            Node* temp = front; 
            front = front->next; 
            delete temp; 
        } 
    } 
}; 
  
class CircularQueue { 
    int arr[6]; 
    int front; 
    int rear; 
     
public: 
    CircularQueue() { 
        front = rear = -1; 
    } 
     
    bool isFull() { 
        return (rear + 1) % 6 == front; 
    } 
     
    bool isEmpty() { 
        return front == -1; 
    } 
     
    void enqueue(int val) { 
        if(isFull()) { 
            cout << "Queue Overflow! Cannot enqueue " << val << endl; 
            return; 
        } 
        if(isEmpty()) { 
            front = rear = 0; 
        } 
        else { 
            rear = (rear + 1) % 6; 
        } 
        arr[rear] = val; 
    } 
     
    int dequeue() { 
        if(isEmpty()) { 
            cout << "Queue Underflow" << endl; 
            return -1; 
        } 
        int removedValue = arr[front]; 
         
        if(front == rear) { 
            front = rear = -1; 
        } 
        else { 
            front = (front + 1) % 6; 
        } 
        return removedValue; 
    } 
     
    void display() { 
        if(isEmpty()) { 
            cout << "Queue is Empty" << endl; 
            return; 
        } 
        int i = front; 
        while(true) { 
            cout << arr[i] << " "; 
            if(i == rear) break; 
            i = (i + 1) % 6; 
        } 
        cout << endl; 
    } 
}; 
  
int main() { 
    cout << "--- Linked List Queue Implementation ---" << endl; 
    Queue q; 
    cout << "Enqueuing 5 values (10, 20, 30, 40, 50):" << endl; 
    q.enqueue(10); 
    q.enqueue(20); 
    q.enqueue(30); 
    q.enqueue(40); 
    q.enqueue(50); 
     
    cout << "Queue Content: "; 
    q.display(); 
     
    cout << "Dequeued from list: " << q.dequeue() << endl; 
    cout << "Dequeued from list: " << q.dequeue() << endl; 
     
    cout << "Queue Content After 2 Dequeues: "; 
    q.display(); 
    cout << endl; 
  
    cout << "--- Circular Queue Implementation (Size 6) ---" << endl; 
    CircularQueue cq; 
     
    cout << "Filling queue to capacity with values 1 to 6..." << endl; 
    cq.enqueue(1); 
    cq.enqueue(2); 
    cq.enqueue(3); 
    cq.enqueue(4); 
    cq.enqueue(5); 
    cq.enqueue(6); 
     
    cq.enqueue(7); 
     
    cout << "Circular Queue Content: "; 
    cq.display(); 
     
    cout << "Dequeued from circular: " << cq.dequeue() << endl; 
    cout << "Dequeued from circular: " << cq.dequeue() << endl; 
     
    cout << "Enqueuing wrap-around values 7 and 8:" << endl; 
    cq.enqueue(7); 
    cq.enqueue(8); 
     
    cout << "Circular Queue Content after Wrap-around: "; 
    cq.display(); 
     
    return 0; 
}
