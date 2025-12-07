#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
using std::cout;
using std::endl;
using namespace std;

// Using clock() is pretty old school and does not take advantage
// of better precision timers.  But is fine for our purposes.  I'll
// show it both ways, but if one is causing problems, just use the other.
using std::clock_t;
const int CLOCKS_PER_MS = CLOCKS_PER_SEC/1000;  // clock per milliseconds

// If using C++ 14, this is better as constexpr
const int NUMBERS_SIZE = 50000;

// Provided by zybooks
int genRandInt(int low, int high) {
  return low + rand() % (high - low + 1);
}

// Provided by zybooks
void fillArrays(int arr1[], int arr2[], int arr3[]) {
  for (int i = 0; i < NUMBERS_SIZE; ++i) {
    arr1[i] = genRandInt(0, NUMBERS_SIZE);
    arr2[i] = arr1[i];
    arr3[i] = arr1[i];
  }
}

/*
sorts the given array in the range from i to k using quicksort method
pivot is the midpoint element
*/
int QPartition(int numbers[], int low, int high) {
  int midpoint = low + (high - low) / 2;
  int pivot = numbers[midpoint];
  
  bool fullySorted = false;

  while(!fullySorted){
    while(numbers[low] < pivot){
      ++low;
    }
    while(pivot < numbers[high]){
      --high;
    }

    if(low >= high){
      fullySorted = true;
    }
    else{
      std::swap(numbers[low], numbers[high]);
      ++low;
      --high;
    }
  }
  return high;
}


void Quicksort_midpoint(int numbers[], int i, int k) {
  if(i >= k){
    return;
  }

  int lowEndIndex = QPartition(numbers, i, k);
  Quicksort_midpoint(numbers, i, lowEndIndex);
  Quicksort_midpoint(numbers, lowEndIndex + 1, k);
}

/*
  this function utilizes different pivot selection technique in quicksort algorithm. Pivot
  is the median of the following three values (leftmost) number[i], midpoint, and rightmost
  modify partition function
*/
void Quicksort_medianOfThree(int numbers[], int i, int k) {
    if(k == i+1){
        if(numbers[i]>numbers[k]){
            std::swap(numbers[i], numbers[k]);
        }
        return;
    }

    if(i >= k) return;

    int mid = numbers[i+(k-i)/2];
    int pivot;

    // finding the pivot
    if(numbers[i]<numbers[mid] && numbers[mid]<numbers[k]) pivot=mid;
    else if(numbers[i]<numbers[mid] && numbers[i]>numbers[k]) pivot=i;
    else pivot=k;

    // the partitioning
    int left = i;
    int right = k;
    while(left <=right){
      while(numbers[left]<pivot && left <= right ){
        left++;
      }
      while(numbers[right]>pivot && left <= right){
        right--;
      }
      // swap the two elements once the two different values are found
      if(left <= right){
          std::swap(numbers[left], numbers[right]);
      }
    }

    // The recursive part of the sort
    Quicksort_midpoint(numbers,i,right);
    Quicksort_midpoint(numbers,right + 1,k);
}

/*
  this function sorts the given array using insertion sort method
*/
void InsertionSort(int numbers[], int numbersSize) {
  int i;
  int j;
  int key;
  int count = 0;

  for(i = 1; i < numbersSize; i++){
    key = numbers[i];
    j = i - 1;
    while(j >= 0 && numbers[j] > key){
      numbers[j + 1] = numbers[j];
      j--;
      count++;
    }
    numbers[j + 1] = key;
  }
}

// We can compare other sorts we've talked about
static void BubbleSort(int numbers[], int n);

static void MergeSort(int numbers[], int left, int right);

// A helper function that will let us know if we have sorted
// everything
static bool is_sorted(int numbers[], int numbersSize) {
  if (numbersSize <= 0) return true;
  int last = numbers[0];
  for (int i=0; i < numbersSize; ++i) {
    int curr = numbers[i];
    if (curr < last) return false;
    last = curr;
  }
  return true;
}

static void copy_vector_into_array(const std::vector<int>& source, int array[]) {
  for (int i=0; i<static_cast<int>(source.size()); ++i) {
    array[i] = source[i];
  }
}

static void RadixSort(int numbers[], int size);

int main() {
  // I'm going to use the same array every time for all the
  // functions.  This is different than the Zybooks suggestion
  // but will give us more consistent timings
  std::vector<int> sample;
  sample.reserve(NUMBERS_SIZE);
  for (int i = 0; i < NUMBERS_SIZE; ++i) {
    sample.push_back(rand() % (NUMBERS_SIZE + 1));
  }

  // We'll run our tests across a bunch of sizes
  int test_sizes[4] = { 10, 100, 1000, 50000 };
  int test_array[NUMBERS_SIZE];
  for (int i=0; i < 4; ++i) {
    int size = test_sizes[i];
    cout << endl;
    cout << "-------------------- size " << size << " --------------------" << endl;

    // BUBBLE SORT
    {
      copy_vector_into_array(sample, test_array);
      clock_t Start = clock();
      BubbleSort(test_array, size);
      clock_t End = clock();
      int elapsedTime = (End - Start)/CLOCKS_PER_MS;
      cout << elapsedTime << " ms" << endl;
    }

    // MERGE SORT
    {
      copy_vector_into_array(sample, test_array);
      clock_t Start = clock();
      MergeSort(test_array, 0, size-1);
      clock_t End = clock();
      int elapsedTime = (End - Start)/CLOCKS_PER_MS;
      cout << elapsedTime << " ms" << endl;
    }

    // RADIX SORT
    {
      copy_vector_into_array(sample, test_array);
      clock_t Start = clock();
      RadixSort(test_array, size);
      clock_t End = clock();
      int elapsedTime = (End - Start)/CLOCKS_PER_MS;
      cout << elapsedTime << " ms" << endl;
    }
  }

  return 0;
}

static void BubbleSort(int numbers[], int n) {
  for (int i = 0; i < n - 1; ++i) {
    for (int j = 0; j < n - i - 1; ++j) {
      if (numbers[j] > numbers[j + 1]) {
        std::swap(numbers[j], numbers[j + 1]);
      }
    }
  }
}

static void merge(int numbers[], int start, int mid, int end) {
  int start2 = mid + 1;

  // If the direct merge is already sorted
  if (numbers[mid] <= numbers[start2]) {
    return;
  }

  // Two pointers to maintain start of both sub-arrays to merge
  while (start <= mid && start2 <= end) {
    // If element 1 is in right place
    if (numbers[start] <= numbers[start2]) {
      start++;
    } else {
      int value = numbers[start2];
      int index = start2;

      // Shift all the elements between element 1
      // element 2, right by 1.
      while (index != start) {
        numbers[index] = numbers[index - 1];
        index--;
      }
      numbers[start] = value;

      // Update all the pointers
      start++;
      mid++;
      start2++;
    }
  }
}

static void MergeSort(int numbers[], int left, int right) {
  if (left < right) {
    int mid = (left + right)/2;
    MergeSort(numbers, left, mid);
    MergeSort(numbers, mid+1, right);
    merge(numbers, left, mid, right);
  }
}

static void RadixSort(int numbers[], int size) {
  // LOTS of assumptions here.  I assume all data are
  // postive integers;

  // I have to do passes based on the digits.  I stop
  // when I extract the largest digit
  int divisor = 1;
  bool more = true;
  for (int pass=0; more ; pass++) {
    // I need 10 buckets with a lot of room in them
    std::vector< std::vector<int> > buckets(10);
    for (int i=0; i < 10; ++i) buckets[i].reserve(NUMBERS_SIZE);

    // I pull off the pass'th digit and use it to put a number
    // into a bucket.  To get it, I divide by 1, 10, 100, 1000
    // and then do a modulo
    more = false;
    for (int i=0; i < size; ++i) {
      int digit = (numbers[i]/divisor)%10;
      if (numbers[i]/divisor/10 > 0) more = true;
      buckets[digit].push_back(numbers[i]);
    }
    divisor *= 10;

    // Copy the buckets back into numbers
    int index = 0;
    for (int i=0; i < 10; ++i) {
      const std::vector<int>& bucket = buckets[i];
      for (int j=0; j<static_cast<int>(bucket.size()); ++j) {
        numbers[index++] = bucket[j];
      }
    }
  }
}
