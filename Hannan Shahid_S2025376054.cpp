#include <iostream>
using namespace std;

// Q1 - Arrays and Searching

// Q1.A.1: Contiguous memory means memory blocks are consecutive. Arrays use it 
// so we can calculate address directly. Advantage is O(1) access time.

// Q1.A.2: Memory leak is when we allocate memory but dont free it. Example: 
// using new to create array in function but forgetting delete[] before returning.

// Q1.A.3: Fixed size array has size at compile time (int arr[10]). Dynamic 
// array uses new and size is at runtime. Fixed size matters because we cant 
// resize it if we need more space.

// Q1.A.4: Array access is O(1) because we use formula base + index. Linked 
// list is not O(1) because we must traverse from head to find element.

// Q1.B.1
int linearSearch(int arr[], int size, int key)
{
    int i;
    for (i=0; i<size; i++)
    {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

// Q1.B.2
void findMaxMin(int arr[], int size, int &maxVal, int &minVal)
{
    int i;
    maxVal=arr[0];
    minVal=arr[0];
    for (i = 1; i < size; i++)
    {
        if (arr[i] > maxVal) maxVal = arr[i];
        if (arr[i] < minVal) minVal = arr[i];
    }
}

// Q2 - Bubble Sort

// Q2.A.1: Bubble sort compares adjacent elements and swaps if wrong order. 
// Each pass puts largest element at end. Called bubble because elements 
// bubble up to correct position.

// Q2.A.2: Best O(n), Average O(n^2), Worst O(n^2). With optimization flag 
// on sorted array, best case becomes O(n) because we stop early.

// Q2.A.3: Selection sort is better because less swaps. But bubble sort is 
// better if array is almost sorted because of early stop optimization.

// Q2.B.1 and B.2
void bubbleSort(int arr[], int size, int &swapCount)
{
    int pass, j, k;
    swapCount = 0;

    for (pass = 0; pass < size - 1; pass++)
    {
        bool swapped = false;

        for (j=0; j<size-1-pass; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                int temp   = arr[j];
                arr[j]     = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
                swapCount++;
            }
        }

        cout << "After pass " << pass + 1 << ": ";
        for (k = 0; k < size; k++)
            cout << arr[k] << " ";
        cout << endl;

        if (!swapped)
        {
            cout << "Array Sorted" << endl;
            break;
        }
    }
}

// Q3 - Binary Search

// Q3.A.1: Array must be sorted. It matters because we decide which half to 
// search by comparing with middle. If not sorted, we cant know which half.

// Q3.A.2: Dry run with {2,5,8,12,16,23,38,45}, key=23
// Step1: low=0, high=7, mid=3, arr[3]=12, 23>12, low=4
// Step2: low=4, high=7, mid=5, arr[5]=23, found at index 5

// Q3.A.3: Binary search is faster for large n because it divides by 2 each 
// time. Linear is O(n), Binary is O(log n).

// Q3.B.1 and B.2
int binarySearch(int arr[], int size, int key, int &iterations)
{
    int low  = 0;
    int high = size - 1;
    int mid;
    iterations = 0;

    while (low <= high)
    {
        iterations++;
        mid = low + (high - low) / 2;

        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// Q4 - Complexity Analysis

// Q4.A.1: Big O shows how runtime grows with input size. We use it instead 
// of seconds because it doesnt depend on computer speed.

// Q4.A.2: Big O is worst case, Big Omega is best case, Big Theta is when 
// both are same. Like car journey: worst traffic, empty road, normal traffic.

// Q4.A.3: O(1) < O(log n) < O(n) < O(n log n) < O(n^2) < O(2^n)

// Q4.A.4: Space complexity is extra memory used. Temp array of size n is 
// O(n) space because memory grows with n.

// Q4.A.5: No. For large n, O(n log n) always beats O(n^2) even on slow 
// computer. Asymptotic growth wins eventually.

// Q4.B.1
// Nested loop: outer n times, inner n times = O(n^2)
void nestedLoopExample(int arr[], int n)
{
    int i, j, val;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            val = arr[i] + arr[j];
            (void)val;
        }
    }
}

// Single loop: n times = O(n)
void singleLoopExample(int arr[], int n)
{
    int i, val;
    for (i = 0; i < n; i++)
    {
        val = arr[i] * 2;
        (void)val;
    }
}

// Q4.B.2
// Time complexity O(n^2) - nested loops
// Better: sort B first O(n log n), then binary search each A element O(n log n)
bool allElementsExist(int A[], int B[], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        bool found = false;
        for (j = 0; j < n; j++)
        {
            if (A[i] == B[j])
            {
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

// Q5 - Singly Linked List

// Q5.A.1: Singly linked list has nodes with data and next pointer. Memory 
// is not contiguous like array.

// Q5.A.2: Insert head O(1), insert tail O(n), delete by value O(n). Tail 
// and delete need traversal.

// Q5.A.3: Memory leak happens. Always call delete on node before removing 
// reference.
struct Node
{
    int   data;
    Node* next;
};

class LinkedList
{
private:
    Node* head;

public:
    LinkedList()
    {
        head = NULL;
    }

    ~LinkedList()
    {
        Node* current = head;
        Node* nextNode;
        while (current != NULL)
        {
            nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void insertAtHead(int val)
    {
        Node* newNode = new Node;
        newNode->data = val;
        newNode->next = head;
        head          = newNode;
    }

    void insertAtTail(int val)
    {
        Node* newNode = new Node;
        newNode->data = val;
        newNode->next = NULL;

        if (head == NULL)
        {
            head = newNode;
            return;
        }
        Node* current = head;
        while (current->next != NULL)
            current = current->next;
        current->next = newNode;
    }

    void display()
    {
        if (head == NULL)
        {
            cout << "List is empty." << endl;
            return;
        }
        Node* current = head;
        while (current != NULL)
        {
            cout << current->data;
            if (current->next != NULL)
                cout << " -> ";
            current = current->next;
        }
        cout << " -> NULL" << endl;
    }

    void deleteByValue(int val)
    {
        if (head == NULL)
        {
            cout << "List is empty. Cannot delete " << val << "." << endl;
            return;
        }

        if (head->data == val)
        {
            Node* toDelete = head;
            head           = head->next;
            delete toDelete;
            cout << "Deleted " << val << " from the list." << endl;
            return;
        }

        Node* current = head;
        while (current->next != NULL && current->next->data != val)
            current = current->next;

        if (current->next == NULL)
        {
            cout << "Value " << val << " not found in the list." << endl;
            return;
        }

        Node* toDelete = current->next;
        current->next  = toDelete->next;
        delete toDelete;
        cout << "Deleted " << val << " from the list." << endl;
    }
};

int main()
{
    int i;

    cout << "Q1: Arrays and Searching\n" << endl;
    int arr1[10] = {4, 15, 7, 23, 1, 9, 42, 18, 6, 30};
    int idx = linearSearch(arr1, 10, 42);
    if (idx != -1)
        cout << "Linear Search: 42 found at index " << idx << endl;
    else
        cout << "Linear Search: 42 not found." << endl;

    int maxVal, minVal;
    findMaxMin(arr1, 10, maxVal, minVal);
    cout << "Maximum value: " << maxVal << endl;
    cout << "Minimum value: " << minVal << endl;

    cout << "\nQ2: Bubble Sort\n" << endl;

    int arr2[7] = {64, 34, 25, 12, 22, 11, 90};
    int size2   = 7;

    cout << "Before sorting: ";
    for (i = 0; i < size2; i++)
        cout << arr2[i] << " ";
    cout << endl;

    int swapCount = 0;
    bubbleSort(arr2, size2, swapCount);

    cout << "Sorted array : ";
    for (i = 0; i < size2; i++)
        cout << arr2[i] << " ";
    cout << endl;
    cout << "Total swaps  : " << swapCount << endl;

    cout << "\nQ3: Binary Search\n" << endl;

    int arr3[10] = {2, 5, 8, 12, 16, 23, 38, 45, 56, 72};
    int size3    = 10;
    int iters    = 0;

    int result = binarySearch(arr3, size3, 56, iters);
    if (result != -1)
        cout << "Key 56 found at index " << result
             << " in " << iters << " iteration(s)." << endl;
    else
        cout << "Key 56 not found." << endl;

    result = binarySearch(arr3, size3, 99, iters);
    if (result != -1)
        cout << "Key 99 found at index " << result
             << " in " << iters << " iteration(s)." << endl;
    else
        cout << "Key 99 not found after " << iters << " iteration(s)." << endl;

    cout << "\nQ4: Complexity Analysis\n" << endl;

    int demoArr[5] = {1, 2, 3, 4, 5};
    int demoN = 5;
    nestedLoopExample(demoArr, demoN);
    singleLoopExample(demoArr, demoN);
    cout << "nestedLoopExample (O(n^2)) executed successfully." << endl;
    cout << "singleLoopExample (O(n))   executed successfully." << endl;

    int A[3] = {1, 3, 5};
    int B[5] = {5, 3, 1, 7, 9};
    bool res = allElementsExist(A, B, 3);
    cout << "All elements of A exist in B: " << (res ? "Yes" : "No") << endl;

    cout << "\nQ5: Singly Linked List\n" << endl;

    LinkedList list;

    list.insertAtTail(10);
    list.insertAtTail(20);
    list.insertAtHead(5);
    list.insertAtTail(30);
    list.insertAtHead(1);

    cout << "List after insertions  : ";
    list.display();

    list.deleteByValue(20);
    cout << "List after deleting 20 : ";
    list.display();

    list.deleteByValue(99);

    cout << "Final list             : ";
    list.display();

    return 0;
}
