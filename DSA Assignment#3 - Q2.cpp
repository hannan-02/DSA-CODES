#include<iostream> 
using namespace std; 
  
class Stack{ 
    int arr[10]; 
    int top; 
     
public: 
    Stack(){ 
        top = -1; 
    } 
     
    bool isEmpty(){ 
        return top == -1; 
    } 
     
    bool isFull(){ 
        return top == 9; 
    } 
     
    void push(int val){ 
        if(isFull()){ 
            cout << "Stack Overflow" << endl; 
            return; 
        } 
        top++; 
        arr[top] = val; 
    } 
     
    int pop(){ 
        if(isEmpty()){ 
            cout << "Stack Underflow" << endl; 
            return -1; 
        } 
        return arr[top--]; 
    } 
     
    int peek(){ 
        if(isEmpty()){ 
            cout << "Stack is Empty" << endl; 
            return -1; 
        } 
        return arr[top]; 
    } 
     
    void display(){ 
        if(isEmpty()){ 
            cout << "Stack is Empty" << endl; 
            return; 
        } 
        for(int i = top; i >= 0; i--){ 
            cout << arr[i] << " "; 
        } 
        cout << endl; 
    } 
}; 
  
class Node{ 
public: 
    int data; 
    Node* next; 
    Node(int val){ 
        data = val; 
        next = NULL; 
    } 
}; 
  
class StackLL{ 
    Node* top; 
     
public: 
    StackLL(){ 
        top = NULL; 
    } 
     
    bool isEmpty(){ 
        return top == NULL; 
    } 
     
    void push(int val){ 
        Node* newNode = new Node(val); 
        newNode->next = top; 
        top = newNode; 
    } 
     
    int pop(){ 
        if(isEmpty()){ 
            cout << "Stack Underflow" << endl; 
            return -1; 
        } 
        int value = top->data; 
        Node* temp = top; 
        top = top->next; 
        delete temp; 
        return value; 
    } 
     
    int peek(){ 
        if(isEmpty()){ 
            cout << "Stack is Empty" << endl; 
            return -1; 
        } 
        return top->data; 
    } 
     
    void display(){ 
        if(isEmpty()){ 
            cout << "Stack is Empty" << endl; 
            return; 
        } 
        Node* temp = top; 
        while(temp != NULL){ 
            cout << temp->data << " "; 
            temp = temp->next; 
        } 
        cout << endl; 
    } 
}; 
  
int main(){ 
    Stack s1; 
    StackLL s2; 
     
    s1.push(10); 
    s1.push(20); 
    s1.push(30); 
    s1.push(40); 
    s1.push(50); 
     
    s2.push(10); 
    s2.push(20); 
    s2.push(30); 
    s2.push(40); 
    s2.push(50); 
     
    cout << "Array Stack:" << endl; 
    s1.display(); 
     
    cout << "Linked List Stack:" << endl; 
    s2.display(); 
     
    s1.pop(); 
    s1.pop(); 
    s2.pop(); 
    s2.pop(); 
     
    cout << "After popping:" << endl; 
    cout << "Array Stack: "; 
    s1.display(); 
    cout << "Linked List Stack: "; 
    s2.display(); 
     
    cout << "Peek Value (Array Stack): " << s1.peek() << endl; 
    cout << "Peek Value (Linked List Stack): " << s2.peek() << endl; 
     
    return 0; 
}
