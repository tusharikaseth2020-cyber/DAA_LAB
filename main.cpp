
#include <iostream>
#include <string>
#include <algorithm>
#include <queue>
#include <stack>
#include <vector>
#include <climits>
using namespace std;

// ==========================================
// 1. STRUCTURES
// ==========================================

struct Tower
{
    int id;
    string name;
    int capacity;
    double cost;
};

struct Link
{
    int tower1;
    int tower2;
    int distance;
};

// ==========================================
// 2. INPUT TOWER DETAILS
// ==========================================

void inputTowers(Tower towers[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter details for Tower " << i + 1 << endl;

        cout << "Tower ID: ";
        cin >> towers[i].id;

        cout << "Tower Name: ";
        cin >> ws;
        getline(cin, towers[i].name);

        cout << "Capacity: ";
        cin >> towers[i].capacity;

        cout << "Construction Cost: ";
        cin >> towers[i].cost;
    }
}

// ==========================================
// 3. DISPLAY TOWER DETAILS
// ==========================================

void displayTowers(Tower towers[], int n)
{
    cout << "\n========== TOWER DATABASE ==========\n";

    for (int i = 0; i < n; i++)
    {
        cout << "\nTower " << i + 1 << endl;
        cout << "ID: " << towers[i].id << endl;
        cout << "Name: " << towers[i].name << endl;
        cout << "Capacity: " << towers[i].capacity << endl;
        cout << "Construction Cost: " << towers[i].cost << endl;
    }
}

// ==========================================
// 4. DISPLAY NETWORK CONNECTIONS
// ==========================================

void displayLinks(Link links[], int n)
{
    cout << "\n========== NETWORK CONNECTIONS ==========\n";

    for (int i = 0; i < n; i++)
    {
        cout << links[i].tower1 << " <--> "
             << links[i].tower2
             << " | Distance: "
             << links[i].distance << " km" << endl;
    }
}

// ==========================================
// 5. FIND TOWER INDEX USING TOWER ID
// ==========================================

int findTowerIndex(Tower towers[], int n, int id)
{
    for (int i = 0; i < n; i++)
    {
        if (towers[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// ==========================================
// 6. BUILD ADJACENCY MATRIX
// ==========================================

void buildMatrix(Tower towers[], Link links[],
                 int matrix[3][3], int n, int m)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            matrix[i][j] = 0;
        }
    }

    for (int i = 0; i < m; i++)
    {
        int a = findTowerIndex(towers, n, links[i].tower1);
        int b = findTowerIndex(towers, n, links[i].tower2);

        if (a != -1 && b != -1)
        {
            matrix[a][b] = links[i].distance;
            matrix[b][a] = links[i].distance;
        }
        else
        {
            cout << "Invalid tower ID in connection!" << endl;
        }
    }
}

// ==========================================
// 7. DISPLAY ADJACENCY MATRIX
// ==========================================

void displayMatrix(int matrix[3][3])
{
    cout << "\n========== ADJACENCY MATRIX ==========\n";

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cout << matrix[i][j] << "\t";
        }

        cout << endl;
    }
}

// ==========================================
// 8. DIJKSTRA'S SHORTEST PATH
// ==========================================

void dijkstra(Tower towers[], int matrix[3][3],
              int n, int sourceID)
{
    const int INF = 999999;

    int dist[3];
    int parent[3];
    bool visited[3] = {false};

    int source = findTowerIndex(towers, n, sourceID);

    if (source == -1)
    {
        cout << "Starting tower not found!" << endl;
        return;
    }

    for (int i = 0; i < n; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[source] = 0;

    for (int count = 0; count < n - 1; count++)
    {
        int minDist = INF;
        int u = -1;

        for (int i = 0; i < n; i++)
        {
            if (!visited[i] && dist[i] < minDist)
            {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1)
        {
            break;
        }

        visited[u] = true;

        for (int v = 0; v < n; v++)
        {
            if (matrix[u][v] > 0 &&
                !visited[v] &&
                dist[u] != INF &&
                dist[u] + matrix[u][v] < dist[v])
            {
                dist[v] = dist[u] + matrix[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\n========== DIJKSTRA SHORTEST PATH ==========\n";
    cout << "Starting Tower: " << towers[source].name << endl;

    for (int i = 0; i < n; i++)
    {
        cout << "\nDestination: " << towers[i].name << endl;

        if (dist[i] == INF)
        {
            cout << "No route available" << endl;
            continue;
        }

        cout << "Shortest Distance: " << dist[i] << " km" << endl;

        int path[3];
        int pathLength = 0;
        int current = i;

        while (current != -1 && pathLength < 3)
        {
            path[pathLength] = current;
            pathLength++;
            current = parent[current];
        }

        cout << "Actual Route: ";

        for (int j = pathLength - 1; j >= 0; j--)
        {
            cout << towers[path[j]].name;

            if (j > 0)
            {
                cout << " -> ";
            }
        }

        cout << endl;
    }
}

// ==========================================
// 9. PRIM'S MINIMUM SPANNING TREE
// ==========================================

void prim(Tower towers[], int matrix[3][3], int n)
{
    const int INF = 999999;

    int key[3];
    int parent[3];
    bool inMST[3] = {false};

    for (int i = 0; i < n; i++)
    {
        key[i] = INF;
        parent[i] = -1;
    }

    key[0] = 0;

    int totalDistance = 0;

    cout << "\n========== PRIM'S MINIMUM SPANNING TREE ==========\n";

    for (int count = 0; count < n; count++)
    {
        int minKey = INF;
        int u = -1;

        for (int i = 0; i < n; i++)
        {
            if (!inMST[i] && key[i] < minKey)
            {
                minKey = key[i];
                u = i;
            }
        }

        if (u == -1)
        {
            break;
        }

        inMST[u] = true;

        if (parent[u] != -1)
        {
            cout << towers[parent[u]].name
                 << " -- "
                 << towers[u].name
                 << " : "
                 << matrix[u][parent[u]]
                 << " km" << endl;

            totalDistance += matrix[u][parent[u]];
        }

        for (int v = 0; v < n; v++)
        {
            if (matrix[u][v] > 0 &&
                !inMST[v] &&
                matrix[u][v] < key[v])
            {
                key[v] = matrix[u][v];
                parent[v] = u;
            }
        }
    }

    int connected = 0;

    for (int i = 0; i < n; i++)
    {
        if (inMST[i])
        {
            connected++;
        }
    }

    if (connected != n)
    {
        cout << "Network is disconnected. No complete MST exists.\n";
    }
    else
    {
        cout << "Total MST Distance: "
             << totalDistance << " km" << endl;
    }
}

// ==========================================
// 10. DISJOINT SET FUNCTIONS FOR KRUSKAL
// ==========================================

int findSet(int parent[], int x)
{
    if (parent[x] != x)
    {
        parent[x] = findSet(parent, parent[x]);
    }

    return parent[x];
}

void unionSet(int parent[], int rank[], int x, int y)
{
    int rootX = findSet(parent, x);
    int rootY = findSet(parent, y);

    if (rootX == rootY)
    {
        return;
    }

    if (rank[rootX] < rank[rootY])
    {
        parent[rootX] = rootY;
    }
    else if (rank[rootX] > rank[rootY])
    {
        parent[rootY] = rootX;
    }
    else
    {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

// ==========================================
// 11. KRUSKAL'S MINIMUM SPANNING TREE
// ==========================================

void kruskal(Tower towers[], Link links[], int n, int m)
{
    Link sortedLinks[10];

    for (int i = 0; i < m; i++)
    {
        sortedLinks[i] = links[i];
    }

    // Sort links by distance using Bubble Sort
    for (int i = 0; i < m - 1; i++)
    {
        for (int j = 0; j < m - i - 1; j++)
        {
            if (sortedLinks[j].distance >
                sortedLinks[j + 1].distance)
            {
                Link temp = sortedLinks[j];
                sortedLinks[j] = sortedLinks[j + 1];
                sortedLinks[j + 1] = temp;
            }
        }
    }

    int parent[3];
    int rank[3] = {0};

    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    int selectedEdges = 0;
    int totalDistance = 0;

    cout << "\n========== KRUSKAL'S MINIMUM SPANNING TREE ==========\n";

    for (int i = 0; i < m && selectedEdges < n - 1; i++)
    {
        int u = findTowerIndex(towers, n, sortedLinks[i].tower1);
        int v = findTowerIndex(towers, n, sortedLinks[i].tower2);

        if (u == -1 || v == -1 || u == v)
        {
            continue;
        }

        int rootU = findSet(parent, u);
        int rootV = findSet(parent, v);

        if (rootU != rootV)
        {
            cout << towers[u].name << " -- "
                 << towers[v].name << " : "
                 << sortedLinks[i].distance << " km\n";

            unionSet(parent, rank, rootU, rootV);

            totalDistance += sortedLinks[i].distance;
            selectedEdges++;
        }
    }

    if (selectedEdges != n - 1)
    {
        cout << "Network is disconnected. No complete MST exists.\n";
    }
    else
    {
        cout << "Total MST Distance: "
             << totalDistance << " km\n";
    }
}

// ==========================================
// 12. MERGE SORT
// ==========================================

void merge(int arr[], int left, int mid, int right)
{
    int temp[100];

    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        if (arr[i] <= arr[j])
        {
            temp[k++] = arr[i++];
        }
        else
        {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid)
    {
        temp[k++] = arr[i++];
    }

    while (j <= right)
    {
        temp[k++] = arr[j++];
    }

    for (int x = left; x <= right; x++)
    {
        arr[x] = temp[x];
    }
}

void mergeSort(int arr[], int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);

        merge(arr, left, mid, right);
    }
}

// ==========================================
// 13. QUICK SORT
// ==========================================

int partition(int arr[], int low, int high)
{
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;

            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

void quickSort(int arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// ==========================================
// 14. ITERATIVE BINARY SEARCH
// ==========================================

int binarySearchIterative(int arr[], int n, int target)
{
    int low = 0;
    int high = n - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            return mid;
        }

        if (arr[mid] < target)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    return -1;
}

// ==========================================
// 15. RECURSIVE BINARY SEARCH
// ==========================================

int binarySearchRecursive(int arr[], int low,
                          int high, int target)
{
    if (low > high)
    {
        return -1;
    }

    int mid = low + (high - low) / 2;

    if (arr[mid] == target)
    {
        return mid;
    }

    if (arr[mid] < target)
    {
        return binarySearchRecursive(
            arr, mid + 1, high, target);
    }

    return binarySearchRecursive(
        arr, low, mid - 1, target);
}

// ==========================================
// 16. DISPLAY ARRAY
// ==========================================

void displayArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

// ==========================================
// 17. TEST SORTING AND SEARCHING
// ==========================================

void testSortingSearching(Link links[], int m)
{
    int mergeArr[100];
    int quickArr[100];

    for (int i = 0; i < m; i++)
    {
        mergeArr[i] = links[i].distance;
        quickArr[i] = links[i].distance;
    }

    cout << "\n========== SORTING AND SEARCHING ==========\n";

    cout << "\nOriginal Link Distances: ";
    displayArray(mergeArr, m);

    // Merge Sort
    mergeSort(mergeArr, 0, m - 1);

    cout << "After Merge Sort: ";
    displayArray(mergeArr, m);

    // Quick Sort
    quickSort(quickArr, 0, m - 1);

    cout << "After Quick Sort: ";
    displayArray(quickArr, m);

    // Binary Search
    int target;

    cout << "\nEnter distance to search: ";
    cin >> target;

    int result1 = binarySearchIterative(
        mergeArr, m, target);

    int result2 = binarySearchRecursive(
        mergeArr, 0, m - 1, target);

    if (result1 != -1)
    {
        cout << "Iterative Binary Search: Found at index "
             << result1 << endl;
    }
    else
    {
        cout << "Iterative Binary Search: Not Found\n";
    }

    if (result2 != -1)
    {
        cout << "Recursive Binary Search: Found at index "
             << result2 << endl;
    }
    else
    {
        cout << "Recursive Binary Search: Not Found\n";
    }
}

// ==========================================
// 18. MAXIMUM SUBARRAY SUM - DIVIDE AND CONQUER
// ==========================================

int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

int maxCrossingSum(int arr[], int left, int mid, int right)
{
    int sum = 0;
    int leftSum = -999999;

    for (int i = mid; i >= left; i--)
    {
        sum += arr[i];

        if (sum > leftSum)
        {
            leftSum = sum;
        }
    }

    sum = 0;
    int rightSum = -999999;

    for (int i = mid + 1; i <= right; i++)
    {
        sum += arr[i];

        if (sum > rightSum)
        {
            rightSum = sum;
        }
    }

    return leftSum + rightSum;
}

int maxSubarraySum(int arr[], int left, int right)
{
    if (left == right)
    {
        return arr[left];
    }

    int mid = left + (right - left) / 2;

    int leftResult = maxSubarraySum(arr, left, mid);
    int rightResult = maxSubarraySum(arr, mid + 1, right);
    int crossResult = maxCrossingSum(arr, left, mid, right);

    return maxValue(
        maxValue(leftResult, rightResult),
        crossResult);
}

// ==========================================
// 19. FAST EXPONENTIATION
// ==========================================

long long fastPower(long long base, int exponent)
{
    if (exponent == 0)
    {
        return 1;
    }

    long long half = fastPower(base, exponent / 2);

    if (exponent % 2 == 0)
    {
        return half * half;
    }

    return base * half * half;
}

// ==========================================
// 20. CELEBRITY PROBLEM
// ==========================================

int findCelebrity(int knows[4][4], int n)
{
    int candidate = 0;

    // Find a possible celebrity
    for (int i = 1; i < n; i++)
    {
        if (knows[candidate][i] == 1)
        {
            candidate = i;
        }
    }

    // Verify the candidate
    for (int i = 0; i < n; i++)
    {
        if (i != candidate)
        {
            if (knows[candidate][i] == 1 ||
                knows[i][candidate] == 0)
            {
                return -1;
            }
        }
    }

    return candidate;
}

// ==========================================
// 21. CLASSICAL MATRIX MULTIPLICATION
// ==========================================

void classicalMultiply(int A[8][8], int B[8][8],
                       int C[8][8], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = 0;

            for (int k = 0; k < n; k++)
            {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// ==========================================
// 22. MATRIX ADDITION AND SUBTRACTION
// ==========================================

void addMatrices(int A[8][8], int B[8][8],
                 int C[8][8], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

void subtractMatrices(int A[8][8], int B[8][8],
                      int C[8][8], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}

// ==========================================
// 23. STRASSEN MATRIX MULTIPLICATION
// Supports square matrices of power-of-two size,
// up to 8 x 8.
// ==========================================

void strassenMultiply(int A[8][8], int B[8][8],
                      int C[8][8], int n)
{
    if (n == 1)
    {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int half = n / 2;

    int A11[8][8] = {0}, A12[8][8] = {0};
    int A21[8][8] = {0}, A22[8][8] = {0};

    int B11[8][8] = {0}, B12[8][8] = {0};
    int B21[8][8] = {0}, B22[8][8] = {0};

    int M1[8][8] = {0}, M2[8][8] = {0};
    int M3[8][8] = {0}, M4[8][8] = {0};
    int M5[8][8] = {0}, M6[8][8] = {0};
    int M7[8][8] = {0};

    int X[8][8] = {0}, Y[8][8] = {0};
    int Temp[8][8] = {0};

    // Divide matrices into four blocks
    for (int i = 0; i < half; i++)
    {
        for (int j = 0; j < half; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + half];
            A21[i][j] = A[i + half][j];
            A22[i][j] = A[i + half][j + half];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + half];
            B21[i][j] = B[i + half][j];
            B22[i][j] = B[i + half][j + half];
        }
    }

    // M1 = (A11 + A22)(B11 + B22)
    addMatrices(A11, A22, X, half);
    addMatrices(B11, B22, Y, half);
    strassenMultiply(X, Y, M1, half);

    // M2 = (A21 + A22)B11
    addMatrices(A21, A22, X, half);
    strassenMultiply(X, B11, M2, half);

    // M3 = A11(B12 - B22)
    subtractMatrices(B12, B22, Y, half);
    strassenMultiply(A11, Y, M3, half);

    // M4 = A22(B21 - B11)
    subtractMatrices(B21, B11, Y, half);
    strassenMultiply(A22, Y, M4, half);

    // M5 = (A11 + A12)B22
    addMatrices(A11, A12, X, half);
    strassenMultiply(X, B22, M5, half);

    // M6 = (A21 - A11)(B11 + B12)
    subtractMatrices(A21, A11, X, half);
    addMatrices(B11, B12, Y, half);
    strassenMultiply(X, Y, M6, half);

    // M7 = (A12 - A22)(B21 + B22)
    subtractMatrices(A12, A22, X, half);
    addMatrices(B21, B22, Y, half);
    strassenMultiply(X, Y, M7, half);

    // C11 = M1 + M4 - M5 + M7
    addMatrices(M1, M4, X, half);
    subtractMatrices(X, M5, Y, half);
    addMatrices(Y, M7, C, half);

    // C12 = M3 + M5
    addMatrices(M3, M5, X, half);

    // C21 = M2 + M4
    addMatrices(M2, M4, Y, half);

    // C22 = M1 - M2 + M3 + M6
    subtractMatrices(M1, M2, X, half);
    addMatrices(X, M3, Y, half);
    addMatrices(Y, M6, Temp, half);

    // Combine four result blocks
    for (int i = 0; i < half; i++)
    {
        for (int j = 0; j < half; j++)
        {
            C[i][j + half] = X[i][j];
            C[i + half][j] = Y[i][j];
            C[i + half][j + half] = Temp[i][j];
        }
    }
}

// ==========================================
// 24. DISPLAY MATRIX
// ==========================================

void displaySmallMatrix(int matrix[8][8], int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << matrix[i][j] << "\t";
        }

        cout << endl;
    }
}

// ==========================================
// 25. TEST DIVIDE AND CONQUER ALGORITHMS
// ==========================================

void testDivideAndConquer()
{
    cout << "\n========== DIVIDE AND CONQUER ==========\n";

    // Maximum Subarray
    int arr[] = {-2, -3, 4, -1, -2, 1, 5, -3};

    int n = 8;

    cout << "\nMaximum Subarray Sum: "
         << maxSubarraySum(arr, 0, n - 1) << endl;

    // Fast Exponentiation
    cout << "\nFast Power: 2^10 = "
         << fastPower(2, 10) << endl;

    // Celebrity Problem
    int knows[4][4] =
        {
            {0, 1, 1, 1},
            {0, 0, 1, 1},
            {0, 0, 0, 0},
            {0, 1, 1, 0}};

    int celebrity = findCelebrity(knows, 4);

    if (celebrity == -1)
    {
        cout << "\nNo celebrity found.\n";
    }
    else
    {
        cout << "\nCelebrity is Person "
             << celebrity + 1 << endl;
    }

    // Matrix Multiplication
    int A[8][8] = {{1, 2}, {3, 4}};
    int B[8][8] = {{5, 6}, {7, 8}};

    int classicalResult[8][8] = {0};
    int strassenResult[8][8] = {0};

    classicalMultiply(A, B, classicalResult, 2);
    strassenMultiply(A, B, strassenResult, 2);

    cout << "\nClassical Matrix Multiplication:\n";
    displaySmallMatrix(classicalResult, 2);

    cout << "\nStrassen Matrix Multiplication:\n";
    displaySmallMatrix(strassenResult, 2);
}

// ==========================================
// 26. ACTIVITY SELECTION
// ==========================================

struct Activity
{
    int start;
    int finish;
};

void activitySelection(Activity activities[], int n)
{
    // Sort activities by finishing time
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (activities[j].finish > activities[j + 1].finish)
            {
                Activity temp = activities[j];
                activities[j] = activities[j + 1];
                activities[j + 1] = temp;
            }
        }
    }

    cout << "\n========== ACTIVITY SELECTION ==========\n";

    int lastFinish = -1;

    for (int i = 0; i < n; i++)
    {
        if (activities[i].start >= lastFinish)
        {
            cout << "Selected Activity: "
                 << activities[i].start << " - "
                 << activities[i].finish << endl;

            lastFinish = activities[i].finish;
        }
    }
}

// ==========================================
// 27. INTERVAL PARTITIONING
// ==========================================

struct Interval
{
    int start;
    int finish;
};

void intervalPartitioning(Interval intervals[], int n)
{
    // Sort intervals by starting time
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (intervals[j].start > intervals[j + 1].start)
            {
                Interval temp = intervals[j];
                intervals[j] = intervals[j + 1];
                intervals[j + 1] = temp;
            }
        }
    }

    int roomFinish[20];
    int roomCount = 0;

    cout << "\n========== INTERVAL PARTITIONING ==========\n";

    for (int i = 0; i < n; i++)
    {
        int assignedRoom = -1;

        // Find an available room
        for (int j = 0; j < roomCount; j++)
        {
            if (roomFinish[j] <= intervals[i].start)
            {
                assignedRoom = j;
                break;
            }
        }

        // Create a new room if necessary
        if (assignedRoom == -1)
        {
            assignedRoom = roomCount;
            roomCount++;
        }

        roomFinish[assignedRoom] = intervals[i].finish;

        cout << "Interval "
             << intervals[i].start << " - "
             << intervals[i].finish
             << " assigned to Room "
             << assignedRoom + 1 << endl;
    }

    cout << "Minimum Rooms Required: "
         << roomCount << endl;
}

// ==========================================
// 28. HUFFMAN CODING
// ==========================================

struct HuffNode
{
    char symbol;
    int frequency;
    int left;
    int right;
    bool active;
};

void printHuffmanCodes(HuffNode nodes[], int index,
                       string code)
{
    if (nodes[index].left == -1 &&
        nodes[index].right == -1)
    {
        cout << nodes[index].symbol
             << " : " << code << endl;
        return;
    }

    if (nodes[index].left != -1)
    {
        printHuffmanCodes(
            nodes, nodes[index].left, code + "0");
    }

    if (nodes[index].right != -1)
    {
        printHuffmanCodes(
            nodes, nodes[index].right, code + "1");
    }
}

void huffmanCoding(char symbols[], int frequencies[], int n)
{
    HuffNode nodes[40];

    int totalNodes = 2 * n - 1;

    // Initialize leaf nodes
    for (int i = 0; i < n; i++)
    {
        nodes[i].symbol = symbols[i];
        nodes[i].frequency = frequencies[i];
        nodes[i].left = -1;
        nodes[i].right = -1;
        nodes[i].active = true;
    }

    // Build Huffman tree
    for (int i = n; i < totalNodes; i++)
    {
        int first = -1;
        int second = -1;

        // Find two minimum-frequency active nodes
        for (int j = 0; j < i; j++)
        {
            if (!nodes[j].active)
            {
                continue;
            }

            if (first == -1 ||
                nodes[j].frequency < nodes[first].frequency)
            {
                second = first;
                first = j;
            }
            else if (second == -1 ||
                     nodes[j].frequency < nodes[second].frequency)
            {
                second = j;
            }
        }

        if (first == -1 || second == -1)
        {
            break;
        }

        nodes[first].active = false;
        nodes[second].active = false;

        nodes[i].symbol = '\0';
        nodes[i].frequency =
            nodes[first].frequency + nodes[second].frequency;

        nodes[i].left = first;
        nodes[i].right = second;
        nodes[i].active = true;
    }

    cout << "\n========== HUFFMAN CODING ==========\n";

    if (n == 1)
    {
        cout << symbols[0] << " : 0" << endl;
        return;
    }

    if (n > 0)
    {
        printHuffmanCodes(nodes, totalNodes - 1, "");
    }
}

// ==========================================
// 29. TEST GREEDY ALGORITHMS
// ==========================================

void testGreedyAlgorithms()
{
    cout << "\n========== GREEDY ALGORITHMS ==========\n";

    // Activity Selection
    Activity activities[6] =
        {
            {1, 3},
            {2, 5},
            {4, 7},
            {1, 8},
            {8, 9},
            {5, 9}};

    activitySelection(activities, 6);

    // Interval Partitioning
    Interval intervals[5] =
        {
            {1, 4},
            {2, 5},
            {3, 6},
            {6, 8},
            {7, 9}};

    intervalPartitioning(intervals, 5);

    // Huffman Coding
    char symbols[6] =
        {
            'A', 'B', 'C', 'D', 'E', 'F'};

    int frequencies[6] =
        {
            5, 9, 12, 13, 16, 45};

    huffmanCoding(symbols, frequencies, 6);
}

// ==========================================
// 30. DYNAMIC PROGRAMMING
// ==========================================

// ==========================================
// 30A. 0/1 KNAPSACK
// ==========================================

int knapsackDP(int weights[], int values[], int n, int capacity)
{
    int dp[21][101] = {0};

    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            if (i == 0 || w == 0)
            {
                dp[i][w] = 0;
            }
            else if (weights[i - 1] <= w)
            {
                int include = values[i - 1] +
                              dp[i - 1][w - weights[i - 1]];

                int exclude = dp[i - 1][w];

                dp[i][w] = max(include, exclude);
            }
            else
            {
                dp[i][w] = dp[i - 1][w];
            }
        }
    }

    cout << "\nSelected items:\n";

    int w = capacity;

    for (int i = n; i > 0; i--)
    {
        if (dp[i][w] != dp[i - 1][w])
        {
            cout << "Item " << i
                 << " (Weight: " << weights[i - 1]
                 << ", Value: " << values[i - 1]
                 << ")\n";

            w -= weights[i - 1];
        }
    }

    return dp[n][capacity];
}

// ==========================================
// 30B. MATRIX CHAIN MULTIPLICATION
// ==========================================

int matrixChainMultiplication(int dimensions[], int n)
{
    int dp[10][10] = {0};

    for (int length = 2; length <= n; length++)
    {
        for (int i = 1; i <= n - length + 1; i++)
        {
            int j = i + length - 1;

            dp[i][j] = 2147483647;

            for (int k = i; k < j; k++)
            {
                int cost = dp[i][k] +
                           dp[k + 1][j] +
                           dimensions[i - 1] *
                               dimensions[k] *
                               dimensions[j];

                if (cost < dp[i][j])
                {
                    dp[i][j] = cost;
                }
            }
        }
    }

    return dp[1][n];
}

// ==========================================
// 30C. LONGEST COMMON SUBSEQUENCE (LCS)
// ==========================================

int longestCommonSubsequence(string first, string second)
{
    int m = first.length();
    int n = second.length();

    int dp[51][51] = {0};

    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (first[i - 1] == second[j - 1])
            {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            }
            else
            {
                dp[i][j] = max(dp[i - 1][j],
                               dp[i][j - 1]);
            }
        }
    }

    // Reconstruct the LCS string
    string lcs = "";

    int i = m;
    int j = n;

    while (i > 0 && j > 0)
    {
        if (first[i - 1] == second[j - 1])
        {
            lcs = first[i - 1] + lcs;
            i--;
            j--;
        }
        else if (dp[i - 1][j] > dp[i][j - 1])
        {
            i--;
        }
        else
        {
            j--;
        }
    }

    cout << "Longest Common Subsequence: " << lcs << endl;

    return dp[m][n];
}

// ==========================================
// 30D. OPTIMAL BINARY SEARCH TREE
// ==========================================

int optimalBST(int frequencies[], int n)
{
    int dp[21][21] = {0};

    int sum[21] = {0};

    // Calculate prefix sums of frequencies
    for (int i = 0; i < n; i++)
    {
        sum[i + 1] = sum[i] + frequencies[i];
    }

    // Single-key trees
    for (int i = 1; i <= n; i++)
    {
        dp[i][i] = frequencies[i - 1];
    }

    // Build larger trees
    for (int length = 2; length <= n; length++)
    {
        for (int i = 1; i <= n - length + 1; i++)
        {
            int j = i + length - 1;

            dp[i][j] = 2147483647;

            int totalFrequency = sum[j] - sum[i - 1];

            for (int r = i; r <= j; r++)
            {
                int leftCost = (r > i) ? dp[i][r - 1] : 0;
                int rightCost = (r < j) ? dp[r + 1][j] : 0;

                int cost = leftCost + rightCost + totalFrequency;

                if (cost < dp[i][j])
                {
                    dp[i][j] = cost;
                }
            }
        }
    }

    return dp[1][n];
}

// ==========================================
// 31. TEST DYNAMIC PROGRAMMING
// ==========================================

void testDynamicProgramming()
{
    cout << "\n====================================\n";
    cout << "       DYNAMIC PROGRAMMING\n";
    cout << "====================================\n";

    // 0/1 Knapsack
    int weights[4] = {2, 3, 4, 5};
    int values[4] = {3, 4, 5, 6};

    cout << "\n========== 0/1 KNAPSACK ==========\n";

    int maximumValue = knapsackDP(weights, values, 4, 5);

    cout << "Maximum Value: " << maximumValue << endl;

    // Matrix Chain Multiplication
    int dimensions[5] = {10, 20, 30, 40, 30};

    cout << "\n========== MATRIX CHAIN MULTIPLICATION ==========\n";

    cout << "Minimum Multiplications: "
         << matrixChainMultiplication(dimensions, 4)
         << endl;

    // Longest Common Subsequence
    cout << "\n========== LONGEST COMMON SUBSEQUENCE ==========\n";

    int lcsLength = longestCommonSubsequence(
        "TELECOM", "NETWORK");

    cout << "LCS Length: " << lcsLength << endl;

    // Optimal Binary Search Tree
    int frequencies[4] = {10, 20, 30, 40};

    cout << "\n========== OPTIMAL BINARY SEARCH TREE ==========\n";

    cout << "Minimum Search Cost: "
         << optimalBST(frequencies, 4)
         << endl;
}

// ==========================================
// 33. GRAPH DYNAMIC PROGRAMMING
// ==========================================

void bellmanFord(Tower towers[], Link links[], int n, int m, int sourceID)
{
    const int INF = 999999;
    int dist[10];
    int source = findTowerIndex(towers, n, sourceID);
    if (source == -1)
    {
        cout << "Invalid source tower!\n";
        return;
    }
    for (int i = 0; i < n; i++)
        dist[i] = INF;
    dist[source] = 0;

    // The current sample network is undirected, so relax each link both ways.
    for (int pass = 1; pass < n; pass++)
    {
        bool changed = false;
        for (int j = 0; j < m; j++)
        {
            int u = findTowerIndex(towers, n, links[j].tower1);
            int v = findTowerIndex(towers, n, links[j].tower2);
            if (u == -1 || v == -1)
                continue;
            if (dist[u] != INF && dist[u] + links[j].distance < dist[v])
            {
                dist[v] = dist[u] + links[j].distance;
                changed = true;
            }
            if (dist[v] != INF && dist[v] + links[j].distance < dist[u])
            {
                dist[u] = dist[v] + links[j].distance;
                changed = true;
            }
        }
        if (!changed)
            break;
    }

    cout << "\n========== BELLMAN-FORD ==========" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << towers[i].name << " : ";
        if (dist[i] == INF)
            cout << "Unreachable\n";
        else
            cout << dist[i] << " km\n";
    }
}

void floydWarshall(int matrix[3][3], int n)
{
    const int INF = 999999;
    int dist[3][3];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            dist[i][j] = (i == j) ? 0 : (matrix[i][j] == 0 ? INF : matrix[i][j]);

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] != INF && dist[k][j] != INF &&
                    dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    cout << "\n========== FLOYD-WARSHALL DISTANCE MATRIX ==========" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            if (dist[i][j] == INF)
                cout << "INF\t";
            else
                cout << dist[i][j] << "\t";
        cout << endl;
    }
}

int travellingSalesperson(int matrix[3][3], int n)
{
    const int INF = 999999;
    if (n <= 1 || n > 10)
        return 0;
    int dp[1 << 10][10];
    int masks = 1 << n;
    for (int mask = 0; mask < masks; mask++)
        for (int v = 0; v < n; v++)
            dp[mask][v] = INF;
    dp[1][0] = 0;

    for (int mask = 1; mask < masks; mask++)
        for (int u = 0; u < n; u++)
        {
            if (!(mask & (1 << u)) || dp[mask][u] == INF)
                continue;
            for (int v = 0; v < n; v++)
            {
                if ((mask & (1 << v)) || matrix[u][v] <= 0)
                    continue;
                int nextMask = mask | (1 << v);
                int candidate = dp[mask][u] + matrix[u][v];
                if (candidate < dp[nextMask][v])
                    dp[nextMask][v] = candidate;
            }
        }

    int answer = INF, full = masks - 1;
    for (int v = 1; v < n; v++)
        if (dp[full][v] != INF && matrix[v][0] > 0 &&
            dp[full][v] + matrix[v][0] < answer)
            answer = dp[full][v] + matrix[v][0];
    return answer == INF ? -1 : answer;
}

void testGraphDP(Tower towers[], Link links[], int matrix[3][3], int n, int m)
{
    cout << "\n========== GRAPH DYNAMIC PROGRAMMING ==========" << endl;
    bellmanFord(towers, links, n, m, towers[0].id);
    floydWarshall(matrix, n);
    int tour = travellingSalesperson(matrix, n);
    cout << "\nTSP minimum tour distance: ";
    if (tour == -1)
        cout << "No complete tour exists.\n";
    else
        cout << tour << " km\n";
}

// ==========================================
// 34. BACKTRACKING
// ==========================================

bool isSafeQueen(int board[10][10], int row, int col, int n)
{
    for (int i = 0; i < col; i++)
        if (board[row][i])
            return false;
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j])
            return false;
    for (int i = row, j = col; i < n && j >= 0; i++, j--)
        if (board[i][j])
            return false;
    return true;
}

bool solveNQueensUtil(int board[10][10], int col, int n)
{
    if (col == n)
        return true;
    for (int row = 0; row < n; row++)
    {
        if (isSafeQueen(board, row, col, n))
        {
            board[row][col] = 1;
            if (solveNQueensUtil(board, col + 1, n))
                return true;
            board[row][col] = 0;
        }
    }
    return false;
}

void solveNQueens(int n)
{
    if (n < 1 || n > 10)
    {
        cout << "N must be between 1 and 10.\n";
        return;
    }
    int board[10][10] = {0};
    cout << "\n========== N-QUEENS BACKTRACKING ==========" << endl;
    if (!solveNQueensUtil(board, 0, n))
    {
        cout << "No solution exists.\n";
        return;
    }
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << (board[i][j] ? "Q " : ". ");
        cout << endl;
    }
}

bool subsetSumUtil(int arr[], int n, int index, int remaining,
                   int chosen[], int count)
{
    if (remaining == 0)
    {
        cout << "Subset found: ";
        for (int i = 0; i < count; i++)
            cout << chosen[i] << " ";
        cout << endl;
        return true;
    }
    if (index == n || remaining < 0)
        return false;
    chosen[count] = arr[index];
    bool include = subsetSumUtil(arr, n, index + 1,
                                 remaining - arr[index], chosen, count + 1);
    bool exclude = subsetSumUtil(arr, n, index + 1,
                                 remaining, chosen, count);
    return include || exclude;
}

void subsetSum(int arr[], int n, int target)
{
    int chosen[30];
    cout << "\n========== SUBSET SUM BACKTRACKING ==========" << endl;
    if (!subsetSumUtil(arr, n, 0, target, chosen, 0))
        cout << "No subset has the target sum.\n";
}

void testBacktracking()
{
    cout << "\n========== BACKTRACKING TESTS ==========" << endl;
    solveNQueens(4);
    int values[6] = {3, 4, 5, 2, 1, 6};
    subsetSum(values, 6, 9);
}

// ==========================================
// 35. BRANCH AND BOUND FOR 0/1 KNAPSACK
// FIFO, LIFO AND LEAST-BOUND STRATEGIES
// ==========================================

struct BBNode
{
    int level;
    int weight;
    int profit;
    double bound;
};

struct BBItem
{
    int weight;
    int value;
};

bool compareBBItems(BBItem a, BBItem b)
{
    return (double)a.value / a.weight > (double)b.value / b.weight;
}

double calculateBound(BBNode node, BBItem items[], int n, int capacity)
{
    if (node.weight >= capacity)
        return node.profit;
    double result = node.profit;
    int totalWeight = node.weight;
    int next = node.level + 1;
    while (next < n && totalWeight + items[next].weight <= capacity)
    {
        totalWeight += items[next].weight;
        result += items[next].value;
        next++;
    }
    if (next < n)
        result += (capacity - totalWeight) *
                  ((double)items[next].value / items[next].weight);
    return result;
}

int knapsackBranchBound(BBItem original[], int n, int capacity, int strategy)
{
    if (n <= 0 || n > 20 || capacity < 0)
        return 0;
    BBItem items[20];
    for (int i = 0; i < n; i++)
        items[i] = original[i];
    sort(items, items + n, compareBBItems);

    BBNode root;
    root.level = -1;
    root.weight = 0;
    root.profit = 0;
    root.bound = calculateBound(root, items, n, capacity);
    int bestProfit = 0;

    if (strategy == 0) // FIFO queue
    {
        queue<BBNode> q;
        q.push(root);
        while (!q.empty())
        {
            BBNode current = q.front();
            q.pop();
            if (current.bound <= bestProfit || current.level == n - 1)
                continue;
            int next = current.level + 1;
            BBNode included = current;
            included.level = next;
            included.weight += items[next].weight;
            included.profit += items[next].value;
            if (included.weight <= capacity && included.profit > bestProfit)
                bestProfit = included.profit;
            included.bound = calculateBound(included, items, n, capacity);
            if (included.bound > bestProfit)
                q.push(included);
            BBNode excluded = current;
            excluded.level = next;
            excluded.bound = calculateBound(excluded, items, n, capacity);
            if (excluded.bound > bestProfit)
                q.push(excluded);
        }
    }
    else if (strategy == 1) // LIFO stack
    {
        stack<BBNode> st;
        st.push(root);
        while (!st.empty())
        {
            BBNode current = st.top();
            st.pop();
            if (current.bound <= bestProfit || current.level == n - 1)
                continue;
            int next = current.level + 1;
            BBNode included = current;
            included.level = next;
            included.weight += items[next].weight;
            included.profit += items[next].value;
            if (included.weight <= capacity && included.profit > bestProfit)
                bestProfit = included.profit;
            included.bound = calculateBound(included, items, n, capacity);
            if (included.bound > bestProfit)
                st.push(included);
            BBNode excluded = current;
            excluded.level = next;
            excluded.bound = calculateBound(excluded, items, n, capacity);
            if (excluded.bound > bestProfit)
                st.push(excluded);
        }
    }
    else // Least-bound / best-first (highest upper bound first)
    {
        struct CompareBound
        {
            bool operator()(const BBNode &a, const BBNode &b) const
            {
                return a.bound < b.bound;
            }
        };
        priority_queue<BBNode, vector<BBNode>, CompareBound> pq;
        pq.push(root);
        while (!pq.empty())
        {
            BBNode current = pq.top();
            pq.pop();
            if (current.bound <= bestProfit || current.level == n - 1)
                continue;
            int next = current.level + 1;
            BBNode included = current;
            included.level = next;
            included.weight += items[next].weight;
            included.profit += items[next].value;
            if (included.weight <= capacity && included.profit > bestProfit)
                bestProfit = included.profit;
            included.bound = calculateBound(included, items, n, capacity);
            if (included.bound > bestProfit)
                pq.push(included);
            BBNode excluded = current;
            excluded.level = next;
            excluded.bound = calculateBound(excluded, items, n, capacity);
            if (excluded.bound > bestProfit)
                pq.push(excluded);
        }
    }
    return bestProfit;
}

void testBranchAndBound()
{
    BBItem items[4] = {{2, 40}, {3, 50}, {4, 65}, {5, 70}};
    int capacity = 8;
    cout << "\n========== BRANCH AND BOUND KNAPSACK ==========" << endl;
    cout << "FIFO result: " << knapsackBranchBound(items, 4, capacity, 0) << endl;
    cout << "LIFO result: " << knapsackBranchBound(items, 4, capacity, 1) << endl;
    cout << "Least-cost / best-bound result: "
         << knapsackBranchBound(items, 4, capacity, 2) << endl;
}

// ==========================================
// 36. FORD-FULKERSON MAXIMUM FLOW
// ==========================================

bool bfsResidual(int residual[10][10], int source, int sink,
                 int parent[], int n)
{
    bool visited[10] = {false};
    queue<int> q;
    q.push(source);
    visited[source] = true;
    parent[source] = -1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int v = 0; v < n; v++)
            if (!visited[v] && residual[u][v] > 0)
            {
                q.push(v);
                parent[v] = u;
                visited[v] = true;
            }
    }
    return visited[sink];
}

int fordFulkerson(int capacity[10][10], int n, int source, int sink)
{
    int residual[10][10];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            residual[i][j] = capacity[i][j];
    int parent[10], maxFlow = 0;
    while (bfsResidual(residual, source, sink, parent, n))
    {
        int pathFlow = 999999;
        for (int v = sink; v != source; v = parent[v])
            if (residual[parent[v]][v] < pathFlow)
                pathFlow = residual[parent[v]][v];
        for (int v = sink; v != source; v = parent[v])
        {
            int u = parent[v];
            residual[u][v] -= pathFlow;
            residual[v][u] += pathFlow;
        }
        maxFlow += pathFlow;
    }
    return maxFlow;
}

void testFordFulkerson()
{
    int capacity[10][10] = {0};
    capacity[0][1] = 10;
    capacity[0][2] = 5;
    capacity[1][2] = 15;
    capacity[1][3] = 10;
    capacity[2][3] = 10;
    cout << "\n========== FORD-FULKERSON MAXIMUM FLOW ==========" << endl;
    cout << "Maximum network flow: "
         << fordFulkerson(capacity, 4, 0, 3) << " units\n";
}

// ==========================================
// 37. MAXIMUM BIPARTITE MATCHING
// ==========================================

bool matchingDFS(int graph[10][10], int left, bool visited[],
                 int matchRight[], int rightCount)
{
    for (int right = 0; right < rightCount; right++)
    {
        if (graph[left][right] && !visited[right])
        {
            visited[right] = true;
            if (matchRight[right] == -1 ||
                matchingDFS(graph, matchRight[right], visited,
                            matchRight, rightCount))
            {
                matchRight[right] = left;
                return true;
            }
        }
    }
    return false;
}

int maximumBipartiteMatching(int graph[10][10],
                             int leftCount, int rightCount)
{
    int matchRight[10];
    for (int i = 0; i < rightCount; i++)
        matchRight[i] = -1;
    int matches = 0;
    for (int left = 0; left < leftCount; left++)
    {
        bool visited[10] = {false};
        if (matchingDFS(graph, left, visited, matchRight, rightCount))
            matches++;
    }
    cout << "Assignments (left node -> right node):\n";
    for (int r = 0; r < rightCount; r++)
        if (matchRight[r] != -1)
            cout << "Tower/Team " << matchRight[r] + 1
                 << " -> Resource " << r + 1 << endl;
    return matches;
}

void testBipartiteMatching()
{
    int graph[10][10] = {0};
    graph[0][0] = 1;
    graph[0][1] = 1;
    graph[1][1] = 1;
    graph[1][2] = 1;
    graph[2][0] = 1;
    graph[2][2] = 1;
    cout << "\n========== BIPARTITE MATCHING ==========" << endl;
    cout << "Maximum matches: "
         << maximumBipartiteMatching(graph, 3, 3) << endl;
}

// ==========================================
// 38. CHINESE REMAINDER THEOREM
// ==========================================

int extendedGCD(int a, int b, int &x, int &y)
{
    if (b == 0)
    {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int gcd = extendedGCD(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return gcd;
}

long long chineseRemainder(int remainders[], int moduli[], int n)
{
    long long product = 1;
    for (int i = 0; i < n; i++)
        product *= moduli[i];
    long long result = 0;
    for (int i = 0; i < n; i++)
    {
        int x, y;
        int gcd = extendedGCD(moduli[i], (int)(product / moduli[i]), x, y);
        if (gcd != 1)
            return -1; // This implementation requires pairwise coprime moduli.
        long long partial = product / moduli[i];
        long long inverse = y;
        result = (result + remainders[i] * partial * inverse) % product;
    }
    result = (result % product + product) % product;
    return result;
}

void testCRT()
{
    int remainders[3] = {2, 3, 2};
    int moduli[3] = {3, 5, 7};
    cout << "\n========== CHINESE REMAINDER THEOREM ==========" << endl;
    cout << "Smallest solution: "
         << chineseRemainder(remainders, moduli, 3) << endl;
}

// ==========================================
// 39. STRING MATCHING ALGORITHMS
// ==========================================

int naiveSearch(string textValue, string pattern)
{
    int count = 0;
    int n = (int)textValue.length(), m = (int)pattern.length();
    if (m == 0 || m > n)
        return 0;
    for (int i = 0; i <= n - m; i++)
    {
        int j = 0;
        while (j < m && textValue[i + j] == pattern[j])
            j++;
        if (j == m)
        {
            cout << "Match at index " << i << endl;
            count++;
        }
    }
    return count;
}

int rabinKarpSearch(string textValue, string pattern)
{
    const int prime = 101, base = 256;
    int n = (int)textValue.length(), m = (int)pattern.length();
    if (m == 0 || m > n)
        return 0;
    int patternHash = 0, windowHash = 0, h = 1, count = 0;
    for (int i = 0; i < m - 1; i++)
        h = (h * base) % prime;
    for (int i = 0; i < m; i++)
    {
        patternHash = (base * patternHash + pattern[i]) % prime;
        windowHash = (base * windowHash + textValue[i]) % prime;
    }
    for (int i = 0; i <= n - m; i++)
    {
        if (patternHash == windowHash)
        {
            int j = 0;
            while (j < m && textValue[i + j] == pattern[j])
                j++;
            if (j == m)
            {
                cout << "Match at index " << i << endl;
                count++;
            }
        }
        if (i < n - m)
        {
            windowHash = (base * (windowHash - textValue[i] * h) +
                          textValue[i + m]) %
                         prime;
            if (windowHash < 0)
                windowHash += prime;
        }
    }
    return count;
}

void buildLPS(string pattern, int lps[])
{
    int length = 0;
    lps[0] = 0;
    int i = 1, m = (int)pattern.length();
    while (i < m)
    {
        if (pattern[i] == pattern[length])
            lps[i++] = ++length;
        else if (length != 0)
            length = lps[length - 1];
        else
            lps[i++] = 0;
    }
}

int kmpSearch(string textValue, string pattern)
{
    int n = (int)textValue.length(), m = (int)pattern.length();
    if (m == 0 || m > n)
        return 0;
    int lps[100];
    if (m > 100)
        return 0;
    buildLPS(pattern, lps);
    int i = 0, j = 0, count = 0;
    while (i < n)
    {
        if (textValue[i] == pattern[j])
        {
            i++;
            j++;
        }
        if (j == m)
        {
            cout << "Match at index " << i - j << endl;
            count++;
            j = lps[j - 1];
        }
        else if (i < n && textValue[i] != pattern[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }
    return count;
}

int finiteAutomatonSearch(string textValue, string pattern)
{
    int n = (int)textValue.length(), m = (int)pattern.length();
    if (m == 0 || m > 50 || m > n)
        return 0;
    int transition[51][256];
    for (int state = 0; state <= m; state++)
        for (int ch = 0; ch < 256; ch++)
        {
            int next = (state < m && ch == (unsigned char)pattern[state])
                           ? state + 1
                           : 0;
            if (next == 0)
            {
                int limit = state < m ? state : m;
                for (int k = limit; k > 0; k--)
                {
                    if ((unsigned char)pattern[k - 1] != ch)
                        continue;
                    bool same = true;
                    for (int x = 0; x < k - 1; x++)
                        if (pattern[x] != pattern[state - k + 1 + x])
                            same = false;
                    if (same)
                    {
                        next = k;
                        break;
                    }
                }
            }
            transition[state][ch] = next;
        }
    int state = 0, count = 0;
    for (int i = 0; i < n; i++)
    {
        state = transition[state][(unsigned char)textValue[i]];
        if (state == m)
        {
            cout << "Match at index " << i - m + 1 << endl;
            count++;
        }
    }
    return count;
}

void testStringMatching()
{
    string sample = "telecom network tower telecom";
    string pattern = "telecom";
    cout << "\n========== STRING MATCHING ==========" << endl;
    cout << "Naive matches: " << naiveSearch(sample, pattern) << endl;
    cout << "Rabin-Karp matches: " << rabinKarpSearch(sample, pattern) << endl;
    cout << "Finite Automaton matches: " << finiteAutomatonSearch(sample, pattern) << endl;
    cout << "KMP matches: " << kmpSearch(sample, pattern) << endl;
}

// ==========================================
// 40. RUN ALL REMAINING ALGORITHMS
// ==========================================

void testRemainingAlgorithms(Tower towers[], Link links[],
                             int matrix[3][3], int n, int m)
{
    testGraphDP(towers, links, matrix, n, m);
    testBacktracking();
    testBranchAndBound();
    testFordFulkerson();
    testBipartiteMatching();
    testCRT();
    testStringMatching();
}

// ==========================================
// 32. MAIN FUNCTION
// ==========================================

int main()
{
    Tower towers[3];
    Link links[3];

    // Sample network connections
    links[0].tower1 = 101;
    links[0].tower2 = 102;
    links[0].distance = 10;

    links[1].tower1 = 102;
    links[1].tower2 = 103;
    links[1].distance = 15;

    links[2].tower1 = 101;
    links[2].tower2 = 103;
    links[2].distance = 20;

    int matrix[3][3] = {0};

    cout << "====================================\n";
    cout << " TELECOMMUNICATION NETWORK OPTIMIZER\n";
    cout << "====================================\n";

    inputTowers(towers, 3);

    buildMatrix(towers, links, matrix, 3, 3);

    displayTowers(towers, 3);
    displayLinks(links, 3);
    displayMatrix(matrix);

    int sourceID;

    cout << "\nEnter starting Tower ID for Dijkstra: ";
    cin >> sourceID;

    dijkstra(towers, matrix, 3, sourceID);

    prim(towers, matrix, 3);

    kruskal(towers, links, 3, 3);

    testSortingSearching(links, 3);

    testDivideAndConquer();

    testGreedyAlgorithms();

    testDynamicProgramming();

    testRemainingAlgorithms(towers, links, matrix, 3, 3);

    return 0;
}
