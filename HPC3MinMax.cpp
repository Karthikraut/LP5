#include <iostream>
#include <omp.h>
#include <chrono>
#include <cstdlib>

using namespace std;
using namespace chrono;

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];

    // cout << "Enter elements:\n";
    // for (int i = 0; i < n; i++)
    //     cin >> arr[i];

    srand(time(0));

for (int i = 0; i < n; i++)
{
    arr[i] = rand() % 1000;
    
}
cout<<endl;
    // Variables
    int sum = 0;
    int min_val = arr[0];
    int max_val = arr[0];
    double avg;

    // ----------- SEQUENTIAL -----------
    auto start = high_resolution_clock::now();

    int seq_sum = 0, seq_min = arr[0], seq_max = arr[0];

    for (int i = 0; i < n; i++)
    {
        seq_sum += arr[i];
        if (arr[i] < seq_min)
            seq_min = arr[i];
        if (arr[i] > seq_max)
            seq_max = arr[i];
    }

    double seq_avg = (double)seq_sum / n;

    auto end = high_resolution_clock::now();
    double seq_time = duration<double>(end - start).count();

    cout << "\n--- Sequential Results ---\n";
    cout << "Sum: " << seq_sum << endl;
    cout << "Min: " << seq_min << endl;
    cout << "Max: " << seq_max << endl;
    cout << "Average: " << seq_avg << endl;
    cout << "Time: " << seq_time << " sec\n";

    // ----------- PARALLEL -----------
    start = high_resolution_clock::now();

#pragma omp parallel for reduction(+ : sum) reduction(min : min_val) reduction(max : max_val)
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];

        if (arr[i] < min_val)
            min_val = arr[i];

        if (arr[i] > max_val)
            max_val = arr[i];
    }

    avg = (double)sum / n;

    end = high_resolution_clock::now();
    double par_time = duration<double>(end - start).count();

    cout << "\n--- Parallel Results ---\n";
    cout << "Sum: " << sum << endl;
    cout << "Min: " << min_val << endl;
    cout << "Max: " << max_val << endl;
    cout << "Average: " << avg << endl;
    cout << "Time: " << par_time << " sec\n";

    cout << "\nSpeedup: " << seq_time / par_time << endl;

    return 0;
}