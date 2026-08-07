#include <iostream>
#include <cmath>
#include <random>

struct Node
{
    double weight;
    Node *left;
    Node *right;
    int height;
    Node(double w) : weight(w), left(nullptr), right(nullptr), height(1) {}
};

class AVL
{
private:
    Node *root = nullptr;

    // call these functions:

public:
    void insert(double weight)
    {
        root = insert(root, weight);
    }

    void removePure(double weight)
    {
        root = remove(root, weight);
    }

    void removeClosest(double weight)
    {
        if (!root)
            return;
        Node *target = findClosest(root, weight, root);
        if (target->weight != weight)
        {
            std::cout << weight << " not found. Deleting closest: " << target->weight << std::endl;
        }
        else
        {
            std::cout << "Deleting " << weight << ". " << std::endl;
        }
        remove(root, target->weight);
    }

    Node *search(double weight)
    {
        auto searchResult = findClosest(root, weight, root);
        if (searchResult->weight != weight)
        {
            std::cout << weight << " not found, found " << searchResult->weight << " instead. " << std::endl;
        }
        else
        {
            std::cout << "Found. " << std::endl;
        }
        return searchResult;
    }

    void inOrderTraversal()
    {
        inorder(root);
        std::cout << std::endl;
    }
    //------------------------------------------------recursive functions below-----------------------------
private:
    int getHeight(Node *node)
    {
        return node ? node->height : 0;
    }

    int getBalance(Node *node)
    {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    int max(int a, int b)
    {
        return (a > b) ? a : b;
    }

    Node *rotateRight(Node *y)
    {
        Node *x = y->left;
        Node *T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));

        return x;
    }

    Node *rotateLeft(Node *x)
    {
        Node *y = x->right;
        Node *T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));

        return y;
    }

    Node *insert(Node *node, double weight)
    {
        if (!node)
            return new Node(weight);

        if (weight < node->weight)
            node->left = insert(node->left, weight);
        else
            node->right = insert(node->right, weight);

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && weight < node->left->weight)
            return rotateRight(node);
        if (balance < -1 && weight > node->right->weight)
            return rotateLeft(node);
        if (balance > 1 && weight > node->left->weight)
        {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && weight < node->right->weight)
        {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node *minValueNode(Node *node)
    {
        Node *current = node;
        while (current->left)
            current = current->left;
        return current;
    }

    Node *remove(Node *node, double weight)
    {
        if (!node)
            return nullptr;

        if (weight < node->weight)
            node->left = remove(node->left, weight);
        else if (weight > node->weight)
            node->right = remove(node->right, weight);
        else
        {
            if (!node->left || !node->right)
            {
                Node *temp = node->left ? node->left : node->right;
                delete node;
                return temp;
            }
            Node *temp = minValueNode(node->right);
            node->weight = temp->weight;
            node->right = remove(node->right, temp->weight);
        }

        node->height = 1 + max(getHeight(node->left), getHeight(node->right));

        int balance = getBalance(node);

        if (balance > 1 && getBalance(node->left) >= 0)
            return rotateRight(node);
        if (balance > 1 && getBalance(node->left) < 0)
        {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1 && getBalance(node->right) <= 0)
            return rotateLeft(node);
        if (balance < -1 && getBalance(node->right) > 0)
        {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    Node *findClosest(Node *node, double weight, Node *closest)
    {
        if (node == nullptr)
            return closest;

        if (abs(node->weight - weight) < abs(closest->weight - weight))
            closest = node;

        if (weight < node->weight)
            return findClosest(node->left, weight, closest);
        else if (weight > node->weight)
            return findClosest(node->right, weight, closest);
        else
            return node; // exact match
    }

    void inorder(Node *node)
    {
        if (node)
        {
            inorder(node->left);
            std::cout << node->weight << " ";
            inorder(node->right);
        }
    }
};

int main()
{
    AVL avl;

    std::random_device rd;
    std::mt19937 g(rd());
    std::uniform_real_distribution<double> dist(1.0, 100.0);

    for (int i = 0; i < 50; ++i)
    {
        double randomWeight = std::round(dist(g));
        avl.insert(randomWeight);
    }

    avl.inOrderTraversal();
    avl.search(50);
    avl.removeClosest(50);
    avl.inOrderTraversal();

    return 0;
}