#include <iostream>
#include <random>
#include <chrono>

struct Node
{
    double weight;
    Node *left;
    Node *right;

    Node(double w) : weight(w), left(nullptr), right(nullptr) {}
    double getWeight() { return weight; }
};

class BST
{
public:
    Node *root;

    BST() : root(nullptr) {}

    void insert(double weight)
    {
        root = insertRec(root, weight);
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

    Node *originalSearch(double weight)
    {
        auto searchResult = originalSearchRec(root, weight);
        if (searchResult ==nullptr)
        {   
            auto closest = findClosest(root, weight, root);
            std::cout << weight << " not found, found " << closest->weight << " instead. " << std::endl;
            return closest;
        }
        else
        {
            std::cout << "Found. " << std::endl;
            return searchResult;
        }
    }

    void removePure(double weight)
    {
        root = removeRec(root, weight);
    }

    void removeNearest(double weight)
    {

        if (root == nullptr)
        {
            std::cout << "No data available.\n";
            return;
        }

        Node *target = findClosest(root, weight, root);
        if (target->weight != weight)
        {
            std::cout << weight << " not found. Deleting closest: " << target->weight << std::endl;
        }
        else
        {
            std::cout << "Deleting " << weight << ". " << std::endl;
        }

        root = removeRec(root, target->weight);
    }
    void inOrderTraversal()
    {
        inOrderRec(root);
        std::cout << std::endl;
    }
    //------------------------------------------------recursive functions below-----------------------------
private:
    void inOrderRec(Node *node)
    {
        if (node != nullptr)
        {
            inOrderRec(node->left);
            std::cout << node->weight << " ";
            inOrderRec(node->right);
        }
    }

    Node *insertRec(Node *node, double weight)
    {
        if (node == nullptr)
            return new Node(weight);
        if (weight < node->weight)
            node->left = insertRec(node->left, weight);
        else
            node->right = insertRec(node->right, weight);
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

    Node *originalSearchRec(Node *node, double weight)
    {
        if (node == nullptr || node->weight == weight)
            return node;
        if (weight < node->weight)
            return originalSearchRec(node->left, weight);
        else
            return originalSearchRec(node->right, weight);
    }

    Node *removeRec(Node *node, double weight)
    {
        if (node == nullptr)
            return nullptr;

        if (weight < node->weight)
            node->left = removeRec(node->left, weight);
        else if (weight > node->weight)
            node->right = removeRec(node->right, weight);
        else
        {
            // Node to delete found
            if (node->left == nullptr)
            {
                Node *temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr)
            {
                Node *temp = node->left;
                delete node;
                return temp;
            }
            // Node with two children: get inorder successor
            Node *temp = findMin(node->right);
            node->weight = temp->weight;
            node->right = removeRec(node->right, temp->weight);
        }
        return node;
    }

    Node *findMin(Node *node)
    {
        while (node->left != nullptr)
            node = node->left;
        return node;
    }
};

void benchmark(BST data, double weight)
{
    auto start = std::chrono::high_resolution_clock::now();

    data.removeNearest(weight); // call the passed sort function

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;
    std::cout << " took " << duration.count() << " ms\n";
}

int main()
{
    BST bst;

    std::random_device rd;
    std::mt19937 g(rd());
    std::uniform_real_distribution<double> dist(1.0, 100.0);

    for (int i = 0; i < 50; ++i)
    {
        double randomWeight = std::round(dist(g));
        bst.insert(randomWeight);
    }

    std::cout << "Inorder Traversal: ";
    bst.inOrderTraversal();
    bst.originalSearch(45);
    benchmark(bst, 45);
    bst.inOrderTraversal();

    return 0;
}