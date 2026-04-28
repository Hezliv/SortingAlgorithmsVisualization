#include <SFML/Graphics.hpp>
#include <iostream>
#include <algorithm>

using namespace sf;
using namespace std;

#define BUCKET_SIZE 10


void GenerateMass(vector<int>& arr, int n)
{
    arr = vector<int>(n);
    for (int i = 0; i < n; i++)
    {
        arr[i] = 1 + rand() % (n - 1);
    }
}

class Visualization;
void BubbleSort(vector<int>& ar, Visualization& v);
void CocktailSort(vector<int>& ar, Visualization& v);

void SelectionSort(vector<int>& ar, Visualization& v);
void InsertionSort(vector<int>& ar, Visualization& v);
void ShellSort(vector<int>& ar, Visualization& v);

void MergeSort(vector<int>& array, Visualization& v);
template <typename T>
void QuickSort(vector<T>& array, int low, int high, Visualization& v);

void CountingSort(vector<int>& ar, Visualization& v);
void BucketSort(vector<int>& ar, Visualization& v);
void RadixSort(vector<int>& ar, Visualization& v);


class Visualization {
    sf::RenderWindow* window;
    vector<float> margin = { 100.0f, 50.0f, 50.0f, 50.0f };
    Color color = Color::Black;
    vector<RectangleShape> shapes;
public:

    Visualization(unsigned int width, unsigned int height) {
        window = new RenderWindow(VideoMode({width, height}), "Algorithms");
    }

    template <typename T>
    float calculateWidthRect(vector<T>& arr)
    {
        return (static_cast<float>(window->getSize().x) - margin[1] - margin[3]) / arr.size();
    }

    template <typename T>
    float calculateHeightRect(vector<T>& arr, int i, float max)
    {
        return (static_cast<float>(window->getSize().y) - margin[2] - margin[0]) * static_cast<float>(arr[i] / max);
    }

    void setWindowColor(Color color)
    {
        this->color = color;
    }

    template <typename T>
    void update(std::vector<T>& arr, std::vector<sf::RectangleShape>& shapes, int index = -1)
    {
        if (arr.empty()) return;
        window->clear(color);
        int length = arr.size();
        T max = *max_element(arr.begin(), arr.end());
        float width = calculateWidthRect(arr);
        float windowHeight = window->getSize().y;
        for (int i = 0; i < length; i++)
        {
            float height = calculateHeightRect(arr, i, max);
            shapes[i].setSize({ shapes[i].getSize().x, height }); if (i == index) {
                shapes[i].setFillColor(Color::Red);
            }
            else {
                shapes[i].setFillColor(Color::White);
            }
            shapes[i].setPosition({i * width + margin[3], windowHeight - height - margin[2]});
            window->draw(shapes[i]);
        }
        sleep(sf::milliseconds(100));

        window->display();
    }
    template<typename T>
    vector<RectangleShape> visualize(vector<T>& arr)
    {
        int max = *max_element(arr.begin(), arr.end());
        int length = arr.size();
        shapes.reserve(length);

        float width = calculateWidthRect(arr);
        float windowHeight = static_cast<float>(window->getSize().y);
        for (int i = 0; i < length; i++)
        {
            float height = calculateHeightRect(arr, i, max);
            
            RectangleShape rect({ width, height });
            rect.setPosition({ i * width + margin[3], windowHeight - height - margin[2] });
            rect.setFillColor(Color::White);
            rect.setOutlineThickness(-3);
            rect.setOutlineColor(color);
            shapes.push_back(rect);
            cout << "Size:" << rect.getSize().x << " " << rect.getSize().y << "\n";
            cout << "Position:" << rect.getPosition().x << " " << rect.getPosition().y << "\n";
        }

        return shapes;
    }

    void start(vector<int>& arr)
    {
        bool isSorted = false;
        shapes = visualize(arr);
        while (window->isOpen())
        {
            window->clear(color);
            while (const optional event = window->pollEvent())
            {
                if (event->is<Event::Closed>())
                    window->close();
            }
            if(!isSorted)
            {
                //BubbleSort(arr, *this);
                //CocktailSort(arr, *this);
                //InsertionSort(arr, *this);
                //SelectionSort(arr, *this);
                //ShellSort(arr, *this);
                //BucketSort(arr, *this);
                //CountingSort(arr, *this);
                //MergeSort(arr, *this);
                //QuickSort(arr, 0, arr.size() - 1, *this);
                //RadixSort(arr, *this);

                isSorted = true;
            }
            for (auto shape : shapes)
            {
                window->draw(shape);
            }
            window->display();
        }
    }

    vector<RectangleShape>& getShapes()
    {
        return shapes;
    }

    RenderWindow& getWindow()
    {
        return *window;
    }
};

// O(1) space
// O(n^2) time
void ShellSort(vector<int>& ar, Visualization& v)
{
    for (int interval = ar.size() / 2; interval > 0; interval /= 2)
    {
        for (int i = interval; i < ar.size(); i++)
        {
            while (optional event = v.getWindow().pollEvent())
            {
                if (event->is<Event::Closed>())
                    v.getWindow().close();
            }
            int temp = ar[i];
            int j = 0;
            for (j = i; j >= interval && ar[j - interval] > temp; j -= interval)
            {
                ar[j] = ar[j - interval];
                v.update(ar, v.getShapes(), j);
            }
            ar[j] = temp;
            
        }
    }
}

// O(1) space
// O(n^2) time
void SelectionSort(vector<int>& ar, Visualization& v)
{
    size_t index = ar.size() - 1;
    size_t max = 0;

    while (index > 0)
    {
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        for (size_t i = 0; i < index + 1; i++)
        {
            if (ar[max] < ar[i])
            {
                max = i;
            }
        }
        if (index != max)
        {
            swap(ar[max], ar[index]);
            v.update(ar, v.getShapes(), index);
        }
        index--;
        max = 0;
    }
}

// O(1) space
// O(n^2) time
void InsertionSort(vector<int>& ar, Visualization& v)
{
    auto start = chrono::high_resolution_clock::now();


    for (int i = 1; i < ar.size(); i++)
    {
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        int k = ar[i];
        int j = i - 1;
        while (j >= 0) {
            if (ar[j] > k) {
                ar[j + 1] = ar[j];
                v.update(ar, v.getShapes(), j);
                j--;
            }
            else {
                break;
            }
        }
        ar[j + 1] = k;
    }

}

// O(1) space
// O(n^2) time
void BubbleSort(vector<int>& ar, Visualization& v)
{
    for (int i = 0; i < ar.size() - 1; i++)
    {
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        for (int j = 0; j < ar.size() - 1 - i; j++)
        {
            if (ar[j] > ar[j + 1])
            {
                int temp = ar[j];
                ar[j] = ar[j + 1];
                ar[j + 1] = temp;
                v.getShapes()[i].setFillColor(Color::Red);
                v.update(ar, v.getShapes(), j);
            }
        }
    }
}

void Merge(vector<int>& left_array, vector<int>& right_array, vector<int>& array, Visualization& v)
{
    int left_length = left_array.size();
    int right_length = right_array.size();

    int i = 0, l = 0, r = 0;
    while (l < left_length && r < right_length)
    {
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        if (left_array[l] < right_array[r])
        {
            array[i++] = left_array[l++];
        }
        else
        {
            array[i++] = right_array[r++];
        }
        v.update(array, v.getShapes());
    }
    while (l < left_length)
    {
        array[i++] = left_array[l++];
        v.update(array, v.getShapes());
    }
    while (r < right_length)
    {
        array[i++] = right_array[r++];
        v.update(array, v.getShapes());
    }
}

// O(n * log n) time
// O(n) space
void MergeSort(vector<int>& array, Visualization& v)
{
    int length = array.size();
    if (length <= 1) return;

    int middle = length / 2;
    vector<int> left_array(middle, 0);
    vector<int> right_array(length - middle, 0);
    int i = 0;
    int j = 0;
    for (; i < length; i++)
    {
        if (i < middle)
        {
            left_array[i] = array[i];
        }
        else
        {
            right_array[j++] = array[i];
        }
    }
    while (optional event = v.getWindow().pollEvent())
    {
        if (event->is<Event::Closed>())
            v.getWindow().close();
    }
    
    MergeSort(left_array, v);
    MergeSort(right_array, v);
    Merge(left_array, right_array, array, v);
    
}

// O(1) space
// O(n) time
template <typename T>
int Partition(vector<T>& ar, int low, int high) // Hoare's Partition algorithm
{
    int i = low - 1;
    int j = high + 1;
    T pivot = ar[(low + high) / 2];
    while (true)
    {
        do { i++; } while (ar[i] < pivot);
        do { j--; } while (ar[j] > pivot);

        if (i >= j)
        {
            return j;
        }
        swap(ar[i], ar[j]);
    }
}

//Ω(n log n) best
//O(n ^ 2) 
template <typename T>
void QuickSort(vector<T>& array, int low, int high, Visualization& v)
{
    if (low < high)
    {
        int p = Partition(array, low, high);
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        v.update(array, v.getShapes());
        QuickSort(array, low, p, v);
        QuickSort(array, p + 1, high, v);
    }

}

//O(n^2)
void CocktailSort(vector<int>& ar, Visualization& v)
{
    int length = ar.size();
    int start = 0;
    int end = length - 1;
    bool swapped = true;
    while (swapped)
    {
        for (int i = start; i < end; i++)
        {
            while (optional event = v.getWindow().pollEvent())
            {
                if (event->is<Event::Closed>())
                    v.getWindow().close();
            }
            if (ar[i] > ar[i + 1])
            {
                swap(ar[i], ar[i + 1]);
                v.update(ar, v.getShapes(), i);
                swapped = true;
            }
        }
        if (!swapped) break;
        swapped = false;
        end--;
        for (int i = end - 1; i >= start; i--)
        {
            while (optional event = v.getWindow().pollEvent())
            {
                if (event->is<Event::Closed>())
                    v.getWindow().close();
            }
            if (ar[i] > ar[i + 1])
            {
                swap(ar[i], ar[i + 1]);
                v.update(ar, v.getShapes(), i);
                swapped = true;
            }
        }
        start++;
    }
}

// O(n + k) time
// O(n + k) space
void CountingSort(vector<int>& ar, Visualization& v)
{
    if (ar.size() == 0) return;
    auto [min_it, max_it] = minmax_element(ar.begin(), ar.end());
    int max_val = *max_it;
    int min_val = *min_it;
    int length = ar.size();
    int range = max_val - min_val + 1;

    vector<int> cnt(size_t(range), 0);
    for (int i = 0; i < length; i++)
    {
        cnt[ar[i] - min_val]++;
    }
    int z = 0;
    for (int i = 0; i < range; i++)
    {
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        while (cnt[i] > 0)
        {
            ar[z++] = i + min_val;
            cnt[i]--;
            v.update(ar, v.getShapes(), i);
        }
    }
}

//O(n^2) time
//O(n + k) space
void BucketSort(vector<int>& ar, Visualization& v)
{
    
    int length = ar.size();
    auto res = minmax_element(ar.begin(), ar.end());
    vector<vector<float>> buckets(BUCKET_SIZE);
    for (int i = 0; i < length; i++)
    {
        int index = (ar[i] - *res.first) * (BUCKET_SIZE - 1) / (*res.second - *res.first);
        buckets[index].push_back(ar[i]);
    }
    for (int i = 0; i < BUCKET_SIZE; i++)
    {
        QuickSort(buckets[i], 0, buckets[i].size() - 1, v);
    }
    int out = 0;
    for (int i = 0; i < BUCKET_SIZE; i++)
    {
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        for (int j = 0; j < buckets[i].size(); j++)
        {
            ar[out++] = buckets[i][j];
            v.update(ar, v.getShapes());
        }
    }
}

void CountingSortForRadix(vector<int>& ar, int exp, Visualization& v)
{
    vector<int> cnt(BUCKET_SIZE, 0);
    int length = ar.size();
    vector<int> out(length, 0);

    for (int i = 0; i < length; i++)
    {
        int digit = (ar[i] / exp) % 10;
        cnt[digit]++;
    }

    for (int i = 1; i < BUCKET_SIZE; i++)
    {
        cnt[i] += cnt[i - 1];
    }

    for (int i = length - 1; i >= 0; i--)
    {
        while (optional event = v.getWindow().pollEvent())
        {
            if (event->is<Event::Closed>())
                v.getWindow().close();
        }
        int digit = (ar[i] / exp) % 10;
        out[cnt[digit] - 1] = ar[i];
        cnt[digit]--;
        v.update(out, v.getShapes(), i);
    }
    ar = out;
}

//O(n*k) time
//O(n + k) space
void RadixSort(vector<int>& ar, Visualization& v)
{
    if (ar.empty()) return;
    int max_val = *max_element(ar.begin(), ar.end());
    for (int exp = 1; max_val / exp > 0; exp *= 10)
    {
        CountingSortForRadix(ar, exp, v);
    }
}

// i can add a menu to choose which algorithm i wand to sort mass
// and sounds with which columns were change

int main()
{
    Visualization vs(1200, 700);
    vector<int> ar;
    GenerateMass(ar, 30);
    vs.start(ar);
}

