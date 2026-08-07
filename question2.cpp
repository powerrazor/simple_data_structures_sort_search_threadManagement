#include <iostream>
#include <vector>
#include <chrono>
#include <functional>
#include <algorithm> 
#include <random>
#include <thread>



//insertion sort
void insertionSort(std::vector<int>& arr) {
    for (int i = 1; i < arr.size(); ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

//quick sort
void quickSort(std::vector<int>& arr) {
    if (arr.size() <= 1) return;

    int pivot = arr.back();  

    std::vector<int> L;
    std::vector<int> G;

    for (size_t i = 0; i < arr.size() - 1; ++i) {  
        if (arr[i] < pivot)
            L.push_back(arr[i]);
        else
            G.push_back(arr[i]);
    }
    quickSort(L);
    quickSort(G);
    L.push_back(pivot);
    L.insert(L.end(), G.begin(), G.end());
    arr = std::move(L);
}

//merge sort
void merge(const std::vector<int>& left, const std::vector<int>& right, std::vector<int>& arr) {
    int i = 0; // index for left
    int j = 0; // index for right
    int k = 0; // index for arr

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j]) {
            arr[k++] = left[i++];
        } else {
            arr[k++] = right[j++];
        }
    }

    // Copy any remaining elements from left
    while (i < left.size()) {
        arr[k++] = left[i++];
    }

    // Copy any remaining elements from right
    while (j < right.size()) {
        arr[k++] = right[j++];
    }
}

void mergeSort(std::vector<int>& arr) {
    if (arr.size() <= 1) return;

    int mid = arr.size() / 2;
    std::vector<int> left(arr.begin(), arr.begin() + mid);
    std::vector<int> right(arr.begin() + mid, arr.end());

    mergeSort(left);
    mergeSort(right);

    merge(left, right, arr);  // merge back into arr
}



void mergeSortThread(std::vector<int>& arr) {
    if (arr.size()<=1) return;

    int mid = arr.size() / 2;
    std::vector<int> left(arr.begin(), arr.begin()+mid);
    std::vector<int> right(arr.begin()+mid, arr.end());
    std::thread L, R;
    if (left.size()==arr.size()/32){
        L=std::thread(mergeSortThread, std::ref(left));
        R=std::thread(mergeSortThread, std::ref(right));
    }
    else{
    mergeSortThread(left);
    mergeSortThread(right);}
    if (L.joinable()) L.join();
    if (R.joinable()) R.join();
    merge(left, right, arr);
}

//HeapSort
template <typename T>
void heapify(std::vector<T>& arr, int n, int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && arr[l] > arr[largest]) largest = l;
    if (r < n && arr[r] > arr[largest]) largest = r;

    if (largest != i) {
        std::swap(arr[i], arr[largest]);
        heapify(arr, n, largest);
    }
}


void heapSort(std::vector<int>& arr) {
    int n = arr.size();

    // Build max heap
    for (int i = n / 2 - 1; i >= 0; --i)
        heapify(arr, n, i);

    // Extract elements one by one
    for (int i = n - 1; i >= 0; --i) {
        std::swap(arr[0], arr[i]);
        heapify(arr, i, 0);
    }
}


//SelectionSort
void selectionSort(std::vector<int>& arr) {
    for (int i = 0; i < arr.size() - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < arr.size(); ++j) {
            if (arr[j] < arr[minIndex]) minIndex = j;
        }
        std::swap(arr[i], arr[minIndex]);
    }
}


//benchmark
std::vector<int> evenly_random_vector(int size) {
    std::vector<int> data(size);
    std::iota(data.begin(), data.end(), 1);  // fill with 1,2,3,...

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(data.begin(), data.end(), g);  // randomize order
    return data;
}

std::vector<int> reverse_sorted_vector(int size) {
    std::vector<int> data(size);
    std::iota(data.begin(), data.end(), 1);    // fill 1..size
    std::sort(data.rbegin(), data.rend());     // sort descending
    return data;
}

std::vector<int> extreme_distribution_vector(int size) {
    //assumign 9:1 ratio
    std::vector<int> data_big(size/10);
    std::vector<int> data(size-data_big.size());
    std::iota(data.begin(), data.end(), 1);  // fill with 1,2,3,...
    std::iota(data_big.begin(), data_big.end(), pow(size, 2));
    data.insert(data.end(), data_big.begin(), data_big.end());
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(data.begin(), data.end(), g);  // randomize order
    return data;
}

std::vector<int> many_duplicate_vector(int size) {
    std::vector<int> data(size);
    int i=0;
    int j=size/1000;
    while (j<size) {
    std::iota(data.begin()+i, data.begin()+j, 1);
    i=j;
    j+=size/1000;
    } 
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(data.begin(), data.end(), g);  // randomize order
    return data;
}

void benchmark(std::string sort_name, void ((*sort_func)(std::vector<int>&)), std::vector<int> data) {
    auto start = std::chrono::high_resolution_clock::now();

    sort_func(data);  // call the passed sort function

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = end - start;
    std::cout<<sort_name<< " took " << duration.count() << " ms\n";
}




void insertionSort(std::vector<int>& arr, int left, int right) {
    for (int i = left + 1; i <= right; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= left && arr[j] > key) {
            arr[j+1] = arr[j];
            --j;
        }
        arr[j+1] = key;
    }
}

void quickSortInPlace(std::vector<int>& arr, int left, int right) {
    if (left >= right) return;

    // If partition size is small, use insertion sort
    if (right - left + 1 <= 100) {
        insertionSort(arr, left, right);
        return;
    }

    int pivot = arr[left + (right - left) / 2];

    int lt = left;
    int i  = left;
    int gt = right;

    while (i <= gt) {
        if (arr[i] < pivot) {
            std::swap(arr[i], arr[lt]);
            ++lt;
            ++i;
        } else if (arr[i] > pivot) {
            std::swap(arr[i], arr[gt]);
            --gt;
        } else {
            ++i;
        }
    }

    quickSortInPlace(arr, left, lt - 1);
    quickSortInPlace(arr, gt + 1, right);
}

void quickSortInPlace(std::vector<int>& arr) {
    if (arr.size() <= 1) return;
    quickSortInPlace(arr, 0, arr.size() - 1);
}

void quickSortInPlaceThreaded(std::vector<int>& arr, int left, int right) {
    if (left >= right) return;

        // If partition size is small, use insertion sort
    if (right - left + 1 <= 100) {
        insertionSort(arr, left, right);
        return;
    }

    // Pick pivot at middle index
    int pivot = arr[left + (right - left) / 2];

    int lt = left;        // arr[left..lt-1] < pivot
    int i  = left;        // arr[lt..i-1] == pivot
    int gt = right;       // arr[gt+1..right] > pivot

    while (i <= gt) {
        if (arr[i] < pivot) {
            std::swap(arr[i], arr[lt]);
            ++lt;
            ++i;
        } else if (arr[i] > pivot) {
            std::swap(arr[i], arr[gt]);
            --gt;
        } else {
            ++i;
        }
    }

    // Recursively sort partitions
    //quickSortInPlace(arr, left, lt - 1);
    //quickSortInPlace(arr, gt + 1, right);
    std::thread L, G;

    if (lt-1-left> 50000) L = std::thread(quickSortInPlaceThreaded, std::ref(arr), left, lt - 1);
    else quickSortInPlaceThreaded(arr, left, lt-1);

    if (right - (gt + 1)> 50000) G=std::thread(quickSortInPlaceThreaded, std::ref(arr), gt+1, right);
    else quickSortInPlaceThreaded(arr, gt + 1, right);

    if (L.joinable()) L.join();
    if (G.joinable()) G.join();
    
}

void quickSortInPlaceThreaded(std::vector<int>& arr) {
    if (arr.size() <= 1) return;
    quickSortInPlaceThreaded(arr, 0, arr.size() - 1);
}




int main() {
    int vector_size= 1000;
    /*std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    auto even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 5000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 10000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 20000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 30000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 40000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 50000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 100000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);

    vector_size= 500000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements: "<<std::endl;
    even_random=evenly_random_vector(vector_size);
    benchmark("quick", quickSort, even_random);
    benchmark("merge", mergeSort, even_random);
    benchmark("heap", heapSort, even_random);
    benchmark("insertion", insertionSort, even_random);
    benchmark("select", selectionSort, even_random);*/

    vector_size= 320000;
    std::cout<<"Performance benchmark on "<<vector_size<<" elements on Random list: "<<std::endl;
    auto random=evenly_random_vector(vector_size);
    //benchmark("quick", quickSort, random);
    benchmark("quick sort in-place", quickSortInPlace, random);
    benchmark("quick sort in-place with threading", quickSortInPlaceThreaded, random);
    benchmark("merge", mergeSort, random);
    benchmark("mergeTread", mergeSortThread, random);
    benchmark("heap", heapSort, random);
    //benchmark("insertion", insertionSort, random);
    //benchmark("select", selectionSort, random);


    std::cout<<"Performance benchmark on "<<vector_size<<" elements on Reverse sorted list: "<<std::endl;
    random=reverse_sorted_vector(vector_size);
    //benchmark("quick", quickSort, random);
    benchmark("quick sort in-place", quickSortInPlace, random);
    benchmark("quick sort in-place with threading", quickSortInPlaceThreaded, random);
    benchmark("merge", mergeSort, random);
    benchmark("mergeTread", mergeSortThread, random);
    benchmark("heap", heapSort, random);
    //benchmark("insertion", insertionSort, random);
    //benchmark("select", selectionSort, random);

    std::cout<<"Performance benchmark on "<<vector_size<<" elements on Extremely distributed list: "<<std::endl;
    random=extreme_distribution_vector(vector_size);
    //benchmark("quick", quickSort, random);
    benchmark("quick sort in-place", quickSortInPlace, random);
    benchmark("quick sort in-place with threading", quickSortInPlaceThreaded, random);
    benchmark("merge", mergeSort, random);
    benchmark("mergeTread", mergeSortThread, random);
    benchmark("heap", heapSort, random);
    //benchmark("insertion", insertionSort, random);
    //benchmark("select", selectionSort, random);

    std::cout<<"Performance benchmark on "<<vector_size<<" elements on Many duplicate list: "<<std::endl;
    random=many_duplicate_vector(vector_size);
    //benchmark("quick", quickSort, random);
    benchmark("quick sort in-place", quickSortInPlace, random);
    benchmark("quick sort in-place with threading", quickSortInPlaceThreaded, random);
    benchmark("merge", mergeSort, random);
    benchmark("mergeTread", mergeSortThread, random);
    benchmark("heap", heapSort, random);
    //benchmark("insertion", insertionSort, random);
    //benchmark("select", selectionSort, random);


    return 0;
}