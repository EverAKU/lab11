#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
using namespace std;

class Matrix {
private:
    int size;
    vector< vector<int> > data;

public:
    Matrix() {
        size = 0;
    }

    Matrix(int n) {
        size = n;
        data.assign(size, vector<int>(size, 0));
    }

    int getSize() const {
        return size;
    }

    void readFromStream(istream &in) {
        data.assign(size, vector<int>(size, 0));
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                in >> data[i][j];
            }
        }
    }

    void print() const {
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                cout << setw(4) << data[i][j];
            }
            cout << endl;
        }
    }

    int get(int r, int c) const {
        return data[r][c];
    }

    void set(int r, int c, int value) {
        data[r][c] = value;
    }

    int mainDiagonalSum() const {
        int sum = 0;
        for (int i = 0; i < size; i++) {
            sum += data[i][i];
        }
        return sum;
    } 

    int secondaryDiagonalSum() const {
        int sum = 0;
        for (int i = 0; i < size; i++) {
            int j = size - 1 - i;
            sum += data[i][j];
        }
        return sum;
    }

    friend Matrix operator+(const Matrix &a, const Matrix &b) {
        int n = a.size;
        Matrix result(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                result.data[i][j] = a.data[i][j] + b.data[i][j];
            }
        }
        return result;
    }

    friend Matrix operator*(const Matrix &a, const Matrix &b) {
        int n = a.size;
        Matrix result(n);
        for (int i = 0; i < n; i++)  {
            for (int j = 0; j < n; j++) {
                int sum = 0;
                for (int k = 0; k < n; k++) {
                    sum += a.data[i][k] * b.data[k][j];
                }
                result.data[i][j] = sum;
            }
        }
        return result;
    }
};

Matrix swapRows(Matrix m, int r1 = 0, int r2 = 1) {
    int n = m.getSize();
    if (r1 >= 0 && r1 < n && r2 >= 0 && r2 < n && r1 != r2) {
        for (int j = 0; j < n; j++) {
            int temp = m.get(r1, j);
            m.set(r1, j, m.get(r2, j));
            m.set(r2, j, temp);
        }
    }
    return m;
}

Matrix swapCols(Matrix m, int c1, int c2) {
    int n = m.getSize();
    if (c1 >= 0 && c1 < n && c2 >= 0 && c2 < n && c1 != c2) {
        for (int i = 0; i < n; i++) {
            int temp = m.get(i, c1);
            m.set(i, c1, m.get(i, c2));
            m.set(i, c2, temp);
        }
    }
    return m;
}

Matrix updateElement(Matrix m, int row = 0, int col = 0, int value = 100) {
    int n = m.getSize();
    if (row >= 0 && row < n && col >= 0 && col < n) {
        m.set(row, col, value);
    }
    return m;
}

int main() {
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cout << "Could not open file" << endl;
        return 1;
    }

    int n;
    fin >> n;

    Matrix A(n);
    Matrix B(n);

    A.readFromStream(fin);
    B.readFromStream(fin);

    cout << "Matrix A:" << endl;
    A.print();
    cout << endl;

    cout << "Matrix B:" << endl;
    B.print();
    cout << endl;

    Matrix sum = A + B;
    cout << "A + B:" << endl;
    sum.print();
    cout << endl;

    Matrix product = A * B;
    cout << "A * B:" << endl;
    product.print();
    cout << endl;

    cout << "Diagonals of A:" << endl;
    cout << "Sum of main diagonal of A: " << A.mainDiagonalSum() << endl;
    cout << "Sum of secondary diagonal of A: " << A.secondaryDiagonalSum() << endl;
    cout << endl;

    cout << "Diagonals of B:" << endl;
    cout << "Sum of main diagonal of B: " << B.mainDiagonalSum() << endl;
    cout << "Sum of secondary diagonal of B: " << B.secondaryDiagonalSum() << endl;
    cout << endl;

    char choice;
    int r1, r2, c1, c2, ur, uc, val;

    cout << "Choose matrix (A/B) for row swap: ";
    cin >> choice;
    cout << "Enter the two row indices: ";
    if (cin >> r1 >> r2) {
        Matrix baseRows = (choice == 'B' || choice == 'b') ? B : A;
        Matrix rowsSwapped = swapRows(baseRows, r1, r2);
        cout << "Matrix after row swap:" << endl;
        rowsSwapped.print();
        cout << endl;
    }

    cout << "Choose matrix (A/B) for column swap: ";
    cin >> choice;
    cout << "Enter the two column indices: ";
    if (cin >> c1 >> c2) {
        Matrix baseCols = (choice == 'B' || choice == 'b') ? B : A;
        Matrix colsSwapped = swapCols(baseCols, c1, c2);
        cout << "Matrix after column swap:" << endl;
        colsSwapped.print();
        cout << endl;
    }

    cout << "Choose matrix (A/B) to update: ";
    cin >> choice;
    cout << "Enter the row, the column, and the new value: ";
    if (cin >> ur >> uc >> val) {
        Matrix baseUpd = (choice == 'B' || choice == 'b') ? B : A;
        Matrix updated = updateElement(baseUpd, ur, uc, val);
        cout << "Matrix after update:" << endl;
        updated.print();
        cout << endl;
    }

    return 0;
}