#include <iostream>
#include <cmath>

using namespace std;

struct Punto {
    double x, y, z;
};

Punto vectorProductoCruz(Punto A, Punto B) {
    Punto productoCruz;
    productoCruz.x = A.y * B.z - A.z * B.y;
    productoCruz.y = A.z * B.x - A.x * B.z;
    productoCruz.z = A.x * B.y - A.y * B.x;
    return productoCruz;
}

double determinante(Punto A, Punto B) {
    return A.x * B.y - A.y * B.x;
}

Punto obtenerVector(Punto A, Punto B) {
    Punto vector;
    vector.x = B.x - A.x;
    vector.y = B.y - A.y;
    vector.z = B.z - A.z;
    return vector;
}

bool sonColineales(Punto A, Punto B, Punto C) {
    Punto vectorAB = obtenerVector(A, B);
    Punto vectorAC = obtenerVector(A, C);
    Punto productoCruz = vectorProductoCruz(vectorAB, vectorAC);
    return (productoCruz.x == 0 && productoCruz.y == 0 && productoCruz.z == 0);
}

void ecuacionPlano(Punto A, Punto B, Punto C) {
    if (A.x == B.x && A.y == B.y && A.z == B.z) {
        cout << "Los tres puntos son iguales." << endl;
        return;
    }

    if (sonColineales(A, B, C)) {
        cout << "Los puntos están en una misma recta. Por lo tanto, los planos son infinitos." << endl;
        return;
    }

    Punto vectorAB = obtenerVector(A, B);
    Punto vectorAC = obtenerVector(A, C);
    
    Punto normal = vectorProductoCruz(vectorAB, vectorAC);
    
    // Ecuación del plano: Ax + By + Cz + D = 0
    double D = -(normal.x * A.x + normal.y * A.y + normal.z * A.z);

    cout << "La ecuación del plano es: " << endl;
    cout << normal.x << "x + " << normal.y << "y + " << normal.z << "z + (" << D << ") = 0" << endl;
}

int main() {
    Punto A, B, C;

    cout << "Introduce las coordenadas del primer punto (A): ";
    cin >> A.x >> A.y >> A.z;
    cout << "Introduce las coordenadas del segundo punto (B): ";
    cin >> B.x >> B.y >> B.z;
    cout << "Introduce las coordenadas del tercer punto (C): ";
    cin >> C.x >> C.y >> C.z;

    ecuacionPlano(A, B, C);

    return 0;
}
