#include <iostream>
#include <climits>
#include <vector>
#include <algorithm>
#include <string>
#include <cstring>
#include <set>
#include <unordered_map>
#include <list>
#include <iterator>
using namespace std;

class Node
{
public:
    int data;
    Node *next;

    Node(int val)
    {
        data = val;
        next = NULL;
    }
};

class List
{
public:
    Node *head;
    Node *tail;

    List()
    {
        head = NULL;
        tail = NULL;
    }

    void push_front(int val)
    {
        Node *newNode = new Node(val);

        if (head == NULL)
        {
            head = tail = newNode;
        }
        else
        {
            newNode->next = head;
            head = newNode;
        }
    }

    void push_back(int val)
    {
        Node *newNode = new Node(val);

        if (head == NULL)
        {
            tail = head = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void pop_front()
    {
        Node *temp = head;
        head = head->next;
        temp->next = NULL;
        delete temp;
    }

    void pop_back()
    {
        Node *temp = head;

        while (temp->next->next != NULL)
        {
            temp = temp->next;
        }

        temp->next = NULL;
        delete tail;
        tail = temp;
    }

    int searchitr(int val)
    {
        Node *temp = head;
        int pos = 0;

        while (temp != NULL)
        {

            if (temp->data == val)
            {
                return pos;
            }
            temp = temp->next;
            pos++;
        }
    }
    int helper(Node *head, int val)
    {
        Node *temp = head;
        if (temp == NULL)
        {
            return -1;
        }
        if (temp->data == val)
        {
            return 0;
        }
        int a = helper(temp->next, val);

        if (a == -1)
        {
            return -1;
        }

        return a + 1;
    }
    int searchrec(int val)
    {
        return helper(head, val);
    }

    void reverse()
    {
        Node *prev = NULL;
        Node *curr = head;

        while (curr != NULL)
        {
            Node *next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
    }

    int size()
    {
        Node *temp = head;
        int sz = 0;

        while (temp != NULL)
        {
            temp = temp->next;
            sz++;
        }
        return sz;
    }

    void removeNth(int n)
    {

        int sz = size();

        Node *prev = head;

        for (int i = 1; i < (sz - n); i++)
        {
            prev = prev->next;
        }
        Node *ToDel = prev;
        cout << "deleting element" << ToDel->data << endl;
        prev->next = prev->next->next;
    }

    Node *deleteMafterN(Node *head, int M, int N)
    {
        if (M == 0)
        {
            return head;
        }
        if (head == NULL || N == 0)
        {
            return NULL;
        }

        Node *temp = head;
        Node *prev1 = NULL;
        Node *prev2 = NULL;

        while (temp != NULL)
        {
            for (int i = 0; i < N && temp != NULL; i++)
            {
                prev1 = temp;
                temp = temp->next;
            }

            if (temp == NULL)
            {
                break;
            }

            prev1->next = NULL;

            for (int i = 0; i < M && temp != NULL; i++)
            {
                prev2 = temp;
                temp = temp->next;
                delete prev2;
            }

            prev1->next = temp;
        }

        return head;
    }

    void printList()
    {
        Node *temp = head;

        while (temp != NULL)
        {
            cout << temp->data << " -> " << " ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

Node *merge(Node *left, Node *right)
{
    Node *i = left;
    Node *j = right;
    List ans;
    while (i != NULL && j != NULL)
    {
        if (i->data <= j->data)
        {
            ans.push_back(i->data);
            i = i->next;
        }
        else
        {
            ans.push_back(j->data);
            j = j->next;
        }
    }
    while (i != NULL)
    {
        ans.push_back(i->data);
        i = i->next;
    }
    while (j != NULL)
    {
        ans.push_back(j->data);
        j = j->next;
    }

    return ans.head;
}
Node *SplitatMid(Node *head)
{
    Node *slow = head;
    Node *fast = head;
    Node *prev = NULL;

    while (fast != NULL && fast->next != NULL)
    {
        prev = slow;
        slow = slow->next;
        fast = fast->next->next;
    }
    if (prev != NULL)
    {
        prev->next = NULL;
    }

    return slow;
}
Node *mergeSort(Node *head)
{
    if (head == NULL || head->next == NULL)
    {
        return head;
    }

    Node *leftHead = head;
    Node *rightHead = SplitatMid(head);

    Node *left = mergeSort(leftHead);
    Node *right = mergeSort(rightHead);

    return merge(left, right);
}

Node *reverse(Node *head)
{
    Node *prev = NULL;
    Node *curr = head;

    while (curr != NULL)
    {
        Node *next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

Node *zigZagLL(Node *head)
{

    Node *rightHead = SplitatMid(head);
    Node *rightHeadRev = reverse(rightHead);

    Node *left = head;
    Node *right = rightHeadRev;
    Node *tail = right;

    while (left != NULL && right != NULL)
    {
        Node *nextleft = left->next;
        Node *nextright = right->next;

        left->next = right;
        right->next = nextleft;

        tail = right;

        left = nextleft;
        right = nextright;
    }
    if (right != NULL)
    {
        tail->next = right;
    }
    return head;
}

bool isCycle(Node *head)
{
    Node *slow = head;
    Node *fast = head;

    while (fast->next != NULL && fast->next->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            cout << "cycle exists...\n";
            return true;
        }
    }
    cout << "cycle doesn't exists....\n";
    return false;
}

void removeCycle(Node *head)
{
    // detection
    Node *slow = head;
    Node *fast = head;
    bool iscycle = false;

    while (fast->next != NULL && fast->next->next != NULL)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast)
        {
            cout << "cycle exists...\n";
            iscycle = true;
            break;
        }
    }
    if (!iscycle)
    {
        cout << "cycle doesn't exists...\n";
        return;
    }

    slow = head;
    if (slow == fast)
    { // sprecial case

        while (fast->next != slow)
        {
            fast = fast->next;
        }
        fast->next = NULL;
    }
    else
    {
        Node *prev = NULL;
        while (fast != slow)
        {
            prev = fast;
            slow = slow->next;
            fast = fast->next;
        }
        prev->next = NULL;
    }
    cout << "removed cycle...\n";
}
int size(Node *head)
{
    Node *temp = head;
    int size = 0;
    while (temp != NULL)
    {
        temp = temp->next;
        size++;
    }
    return size;
}
Node *Intersn(Node *head1, Node *head2)
{
    int s1 = size(head1);
    int s2 = size(head2);

    int a = abs(s2 - s1);

    Node *p1 = head1;
    Node *p2 = head2;

    if (s1 > s2)
    {
        for (int i = 0; i < a; i++)
        {
            p1 = p1->next;
        }
    }
    else
    {
        for (int i = 0; i < a; i++)
        {
            p2 = p2->next;
        }
    }

    while (p1 != NULL && p2 != NULL)
    {

        if (p1 == p2)
        {
            return p1;
        }
        p1 = p1->next;
        p2 = p2->next;
    }
    return NULL;
}
