#include <iostream>
#include <vector>
#include <concepts>
#include <functional>
using namespace std;

template<typename T>
concept Sortable = requires(T a, T b) {
    { a < b } -> convertible_to<bool>;
};

struct Asc {
    template<Sortable T>
    bool operator()(const T& a, const T& b) const { return a < b; }
};

struct Desc {
    template<Sortable T>
    bool operator()(const T& a, const T& b) const { return a > b; }
};

template<Sortable T, typename Comp = Asc>
void quickSort(vector<T>& vec, Comp comp = Comp{}) {
    if (vec.size() <= 1) return;

    T pivot = vec[vec.size() / 2];
    vector<T> left, right, middle;

    for (auto& elem : vec) {
        if (comp(elem, pivot))
            left.push_back(elem);
        else if (comp(pivot, elem))
            right.push_back(elem);
        else
            middle.push_back(elem);
    }

    quickSort(left, comp);
    quickSort(right, comp);

    vec.clear();
    vec.insert(vec.end(), left.begin(), left.end());
    vec.insert(vec.end(), middle.begin(), middle.end());
    vec.insert(vec.end(), right.begin(), right.end());
}

int main() {
    vector<int> v{5, 2, 9, 1, 3};
    quickSort(v); // par défaut Asc
    for (auto e : v) cout << e << " ";
    cout << endl;

    vector<string> vs{"orange", "apple", "banana"};
    quickSort(vs, Desc{}); // Descendant
    for (auto& s : vs) cout << s << " ";
    cout << endl;

    struct Perso {
        string nom;
        int age;
        bool operator<(const Perso& p) const { return age < p.age; }
    };

    vector<Perso> vp{{"Alice", 30}, {"Bob", 25}, {"Charlie", 35}};
    quickSort(vp); // Ascendant
    for (auto& p : vp) cout << p.nom << "(" << p.age << ") ";
    cout << endl;
}
