#include<iostream>
#include <set>
#include <algorithm>
using namespace std;

int main() {
	const int an = 5, bn = 4;
	int a[an] = { 1, 2, 3, 4, 5 };
	int b[bn] = { 6, 7, 8, 9 };
	int sumA = 0, sumB = 0;
	for (int i = 0; i < an; i++) {
		sumA += a[i];
	}
	for (int i = 0; i < bn; i++) {
		sumB += b[i];
	}
	if (sumA < sumB) {
		for (int i = 0; i < an; i++) {
			cout << a[i] << " ";
		}
		cout << endl;
	}
	else {
		for (int i = 0; i < bn; i++) {
			cout << b[i] << " ";
		}
		cout << endl;
	}
	return 0;
}

//int main() {
//	set<int> A, B;
//	int n, x;
//
//	cin >> n;
//	if (n < 0) return -1;
//	for (int i = 0; i < n; i++) {
//		cin >> x;
//		A.insert(x);
//	}
//	cin >> n;
//	if (n < 0) return -1;
//	for (int i = 0; i < n; i++) {
//		cin >> x;
//		B.insert(x);
//	}
//	if (A.empty() && B.empty()) {
//		cout << "Объединение пусто";
//	}
//	else if (A.empty()) {
//		cout << *B.begin();
//	}
//	else if (B.empty()) {
//		cout << *A.begin();
//	}
//	else {
//		cout << min(*A.begin(), *B.begin());
//	}
//	return 0;
//}