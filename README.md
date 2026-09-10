# Sorting Algorithms Visualization

An interactive sorting algorithm visualizer built in **C++** using the **SFML 3** multimedia library.

The project provides step-by-step graphical representations of classic sorting algorithms (comparisons, element swaps, partitioning, and bucket distribution), dynamically rendering the array state as an animated bar chart with active element highlighting.

---

## 📌 Features

- **Real-time SFML rendering:** Dynamic calculation of bar dimensions (`width`, `height`) and window layout coordinates adapted to any resolution.
- **Visual element tracking:** Elements actively being compared, moved, or swapped are highlighted in red.
- **Responsive event loop:** Handles window events (`Event::Closed`) cleanly during algorithm execution.
- **Comprehensive algorithm suite:** Covers basic quadratic algorithms ($O(n^2)$), efficient divide-and-conquer ($O(n \log n)$), and linear non-comparison/distribution sorts ($O(n + k)$).

---

## 📊 Implemented Algorithms

| Algorithm | Time Complexity (Best / Avg / Worst) | Space Complexity | Classification |
| :--- | :---: | :---: | :--- |
| **Bubble Sort** | $O(n)$ / $O(n^2)$ / $O(n^2)$ | $O(1)$ | Comparison, In-place, Stable |
| **Cocktail Shaker Sort** | $O(n)$ / $O(n^2)$ / $O(n^2)$ | $O(1)$ | Comparison, In-place, Stable |
| **Selection Sort** | $O(n^2)$ / $O(n^2)$ / $O(n^2)$ | $O(1)$ | Comparison, In-place, Unstable |
| **Insertion Sort** | $O(n)$ / $O(n^2)$ / $O(n^2)$ | $O(1)$ | Comparison, In-place, Stable |
| **Shell Sort** | $O(n \log n)$ / $O(n^{4/3})$ / $O(n^2)$ | $O(1)$ | Comparison, In-place, Unstable |
| **Merge Sort** | $O(n \log n)$ / $O(n \log n)$ / $O(n \log n)$ | $O(n)$ | Comparison, Out-of-place, Stable |
| **Quick Sort** (Hoare partition) | $O(n \log n)$ / $O(n \log n)$ / $O(n^2)$ | $O(\log n)$ | Comparison, In-place, Unstable |
| **Counting Sort** | $O(n + k)$ / $O(n + k)$ / $O(n + k)$ | $O(n + k)$ | Non-comparison, Out-of-place, Stable |
| **Bucket Sort** | $O(n + k)$ / $O(n + k)$ / $O(n^2)$ | $O(n + k)$ | Distribution / Hybrid |
| **Radix Sort** (LSD) | $O(n \cdot k)$ / $O(n \cdot k)$ / $O(n \cdot k)$ | $O(n + k)$ | Non-comparison, Out-of-place, Stable |

---

## 🛠 Tech Stack

- **Language:** C++ (C++17 / C++20)
- **Graphics & Windowing:** [SFML 3.x](https://www.sfml-dev.org/) (`sfml-graphics`, `sfml-window`, `sfml-system`)
- **Build & Development Environment:** Visual Studio 2022 (MSVC x64)

---

## 📁 Repository Structure

```text
.
├── AlgorithmsVisualization.sln       # Visual Studio solution file
├── AlgorithmsVisualization.vcxproj   # Visual Studio C++ project file
├── AlgorithmsVisualization.cpp       # Core visualization logic & sorting algorithms
└── SFML/                             # Bundled SFML headers and library binaries
```

---

## 🚀 Build & Run

### Option 1: Visual Studio (Recommended on Windows)
1. Clone or extract the repository:
   ```bash
   git clone https://github.com/<username>/<repo-name>.git
   cd <repo-name>
   ```
2. Open `AlgorithmsVisualization.sln` in **Visual Studio 2022**.
3. Set the build configuration to **Debug** or **Release** and platform to **x64**.
4. Project include (`SFML/include`) and library (`SFML/lib`) directories are preconfigured relative to the solution.
5. Press **F5** (or `Ctrl + F5`) to compile and launch.

### Option 2: Command Line (GCC / Clang on Linux/macOS)
Make sure SFML 3 is installed on your system:
```bash
g++ -std=c++17 AlgorithmsVisualization.cpp -o sort_vis -lsfml-graphics -lsfml-window -lsfml-system
./sort_vis
```

---

## ⚙️ Configuration & Algorithm Selection

Currently, the algorithm to visualize is chosen by uncommenting the corresponding function call inside `Visualization::start(vector<int>& arr)` in `AlgorithmsVisualization.cpp`:

```cpp
if (!isSorted)
{
    // Uncomment the algorithm you wish to run:
    // BubbleSort(arr, *this);
    // CocktailSort(arr, *this);
    // InsertionSort(arr, *this);
    // SelectionSort(arr, *this);
    // ShellSort(arr, *this);
    // BucketSort(arr, *this);
    // CountingSort(arr, *this);
    // MergeSort(arr, *this);
    QuickSort(arr, 0, arr.size() - 1, *this);
    // RadixSort(arr, *this);

    isSorted = true;
}
```

Window dimensions and array sample size can be adjusted in `main`:
```cpp
int main()
{
    Visualization vs(1200, 700); // Window width: 1200, height: 700
    vector<int> ar;
    GenerateMass(ar, 30);        // Generate 30 pseudo-random numbers
    vs.start(ar);
}
```

Animation speed can be tuned via the frame sleep delay in `Visualization::update`:
```cpp
sleep(sf::milliseconds(100)); // Delay (ms) between visual updates
```

---

## Roadmap

- [ ] Interactive on-screen UI menu to select algorithms and array sizes without recompiling.
- [ ] Audio synthesis generating tones based on element values during swaps/comparisons.
- [ ] Playback controls (pause, resume, and step-by-step execution).
- [ ] Real-time counters tracking comparison and swap operations.
