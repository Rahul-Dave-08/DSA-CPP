#include <iostream>
#include <climits>
#include <vector>
#include <algorithm>
#include <string>
#include <cstring>
#include <set>
#include <list>
#include <iterator>
#include <unordered_map>
#include <stack>
#include <queue>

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
};
int main()
{
    List ll;

    ll.push_back(1);
    ll.push_back(2);
    ll.push_back(3);
    ll.push_back(4);
    ll.push_back(5);
    ll.push_back(6);
    ll.push_back(7);
    ll.push_back(8);

    ll.head = ll.deleteMafterN(ll.head, 2, 1);

    ll.printList(); // output => 1 -> 4 -> 7 -> NULL
}