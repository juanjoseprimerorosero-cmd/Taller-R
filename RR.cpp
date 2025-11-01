#include <iostream>
#include <iomanip>
using namespace std;

void leer_arreglo(int *a, size_t n) {
    std::cout << "Ingrese los " << n << " elementos:" << std::endl;
    
    int *fin = a + n; 
    
    for (int *p = a; p < fin; ++p) {

        std::cin >> *p; 
    }
}

void min_max_prom(const int *a, size_t n, int *minv, int *maxv, double *prom) {

    *minv = *a;
    *maxv = *a;
    
    double suma = 0.0;
    
    const int *fin = a + n;

    for (const int *p = a; p < fin; ++p) {
        suma += *p;

        if (*p < *minv) {
            *minv = *p;
        }

        if (*p > *maxv) {
            *maxv = *p;
        }
    }

    *prom = suma / static_cast<double>(n);
}

int main() {
cout << "///////EJERCICIO 1///////";
    size_t n;
    std::cout << "Ingrese el numero de elementos (n): ";
    std::cin >> n;

    if (n == 0) {
        std::cout << "Error: n debe ser al menos 1." << std::endl;
        return 1;
    }

    int *arr = new int[n];

    leer_arreglo(arr, n);

    int minimo;
    int maximo;
    double promedio;

    min_max_prom(arr, n, &minimo, &maximo, &promedio);

    std::cout << "\n--- Resultados ---" << std::endl;
    std::cout << "Minimo:   " << minimo << std::endl;
    std::cout << "Maximo:   " << maximo << std::endl;
    

    std::cout << std::fixed << std::setprecision(4);
    std::cout << "Promedio: " << promedio << std::endl;

    delete[] arr;

    return 0;
}

#include <iostream>
#include <iomanip>
using namespace std;
void leer_arreglo(int *a, size_t n) {
    std::cout << "Ingrese los " << n << " elementos:" << std::endl;
    int *fin = a + n;
    for (int *p = a; p < fin; ++p) {
        std::cin >> *p;
    }
}

void reverse(int *a, size_t i, size_t j) {
    int *inicio = a + i;
    int *fin = a + j;

    while (inicio < fin) {
        int temp = *inicio;
        *inicio = *fin;
        *fin = temp;
        
        inicio++;
        fin--;
    }
}

void rotar_derecha(int *a, size_t n, size_t k) {
    if (n < 2) {
        return;
    }
    
    k = k % n;
    
    if (k == 0) {
        return;
    }

    reverse(a, 0, n - 1);
    reverse(a, 0, k - 1);
    reverse(a, k, n - 1);
}

void imprimir_arreglo(const int *a, size_t n) {
    std::cout << "[";
    const int *fin = a + n;
    
    for (const int *p = a; p < fin; ++p) {
        std::cout << *p;
        if (p < fin - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]" << std::endl;
}

int main() {
cout << "///////EJERCICIO 2///////";
    size_t n;
    std::cout << "Ingrese el tamano del arreglo (n): ";
    std::cin >> n;

    if (n == 0) {
        std::cout << "Arreglo vacio." << std::endl;
        return 0;
    }
    
    int *arr = new int[n];
    
    leer_arreglo(arr, n);

    size_t k;
    std::cout << "Ingrese el desplazamiento (k): ";
    std::cin >> k;

    std::cout << "Arreglo original: ";
    imprimir_arreglo(arr, n);
    
    rotar_derecha(arr, n, k);
    
    std::cout << "Arreglo rotado:   ";
    imprimir_arreglo(arr, n);

    delete[] arr;

    return 0;
}
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <iostream>
#include <iomanip>
#define MAX_LEN 1000
using namespace std;

size_t normalizar_espacios(const char *in, char *out, size_t outcap) {
    const char *src = in;
    char *dst = out;
    int espacio_prev = 0;

    while (*src && isspace((unsigned char)*src)) src++;

    while (*src && (size_t)(dst - out) < outcap - 1) {
        if (isspace((unsigned char)*src)) {
            if (!espacio_prev) {
                *dst++ = ' ';
                espacio_prev = 1;
            }
        } else {
            *dst++ = *src;
            espacio_prev = 0;
        }
        src++;
    }

    if (dst > out && *(dst - 1) == ' ') dst--;

    *dst = '\0';
    return dst - out;
}

int main() {
cout << "///////EJERCICIO 3///////";
    char linea[MAX_LEN + 1];
    char normalizada[MAX_LEN + 1];

    printf("Ingrese una línea de texto:\n");
    if (!fgets(linea, sizeof(linea), stdin)) {
        printf("Error al leer la línea.\n");
        return 1;
    }

    size_t len = strlen(linea);
    if (len > 0 && linea[len - 1] == '\n') linea[len - 1] = '\0';

    size_t nueva_len = normalizar_espacios(linea, normalizada, sizeof(normalizada));

    printf("Texto normalizado: \"%s\"\n", normalizada);
    printf("Longitud: %zu\n", nueva_len);

    return 0;
}
// ejercicio 4
#include <stdio.h>
#include <stdlib.h>

int **mat_crear(size_t m, size_t n) {
    int **A = malloc(m * sizeof(int *));
    if (!A) return NULL;

    for (size_t i = 0; i < m; i++) {
        A[i] = malloc(n * sizeof(int));
        if (!A[i]) {
            for (size_t j = 0; j < i; j++) free(A[j]);
            free(A);
            return NULL;
        }
    }
    return A;
}

void mat_destruir(int **A, size_t m) {
    for (size_t i = 0; i < m; i++) free(A[i]);
    free(A);
}

void mat_datos(int **A, size_t m, size_t n) {
    printf("Ingrese los elementos de la matriz (%zux%zu) separados por espacio:\n", m, n);
    for (size_t i = 0; i < m; i++)
        for (size_t j = 0; j < n; j++)
            if (scanf("%d", &A[i][j]) != 1) {
                printf("Entrada inválida.\n");
                exit(1);
            }
}

void mat_sumas(int **A, size_t m, size_t n, int *sumF, int *sumC) {
    for (size_t i = 0; i < m; i++) sumF[i] = 0;
    for (size_t j = 0; j < n; j++) sumC[j] = 0;

    for (size_t i = 0; i < m; i++) {
        for (size_t j = 0; j < n; j++) {
            sumF[i] += A[i][j];
            sumC[j] += A[i][j];
        }
    }
}

int main() {
    size_t m, n;
    printf("Ingrese el número de filas: ");
    if (scanf("%zu", &m) != 1 || m == 0) {
        printf("Entrada inválida.\n");
        return 1;
    }

    printf("Ingrese el número de columnas: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        printf("Entrada inválida.\n");
        return 1;
    }

    int **mat = mat_crear(m, n);
    if (!mat) {
        printf("Error de memoria.\n");
        return 1;
    }

    mat_datos(mat, m, n);

    int *sumF = malloc(m * sizeof(int));
    int *sumC = malloc(n * sizeof(int));
    if (!sumF || !sumC) {
        printf("Error de memoria.\n");
        mat_destruir(mat, m);
        free(sumF);
        free(sumC);
        return 1;
    }

    mat_sumas(mat, m, n, sumF, sumC);

    printf("Suma por filas: ");
    for (size_t i = 0; i < m; i++) printf("%d ", sumF[i]);
    printf("\nSuma por columnas: ");
    for (size_t j = 0; j < n; j++) printf("%d ", sumC[j]);
    printf("\n");

    mat_destruir(mat, m);
    free(sumF);
    free(sumC);

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//ejercicio 5
typedef struct {
    char nombre[40];
    int edad;
    double promedio;
} Estudiante;

int cmp_prom_desc(const void *a, const void *b) {
    double diff = ((Estudiante *)b)->promedio - ((Estudiante *)a)->promedio;
    if (diff > 0) return 1;
    else if (diff < 0) return -1;
    return 0;
}

int buscar_nombre(Estudiante *v, size_t n, const char *clave) {
    for (size_t i = 0; i < n; i++) {
        if (strcmp(v[i].nombre, clave) == 0)
            return i;
    }
    return -1;
}

int main() {
    size_t n;
    printf("Ingrese el número de estudiantes: ");
    if (scanf("%zu", &n) != 1 || n == 0) {
        printf("Entrada inválida.\n");
        return 1;
    }

    Estudiante *v = malloc(n * sizeof(Estudiante));
    if (!v) {
        printf("Error de memoria.\n");
        return 1;
    }

    getchar();

    for (size_t i = 0; i < n; i++) {
        printf("Estudiante %zu:\n", i + 1);
        printf("Nombre: ");
        fgets(v[i].nombre, 40, stdin);
        // Quitar salto de línea si existe
        size_t len = strlen(v[i].nombre);
        if (len > 0 && v[i].nombre[len - 1] == '\n') v[i].nombre[len - 1] = '\0';

        printf("Edad: ");
        if (scanf("%d", &v[i].edad) != 1) {
            printf("Entrada inválida.\n");
            free(v);
            return 1;
        }

        printf("Promedio: ");
        if (scanf("%lf", &v[i].promedio) != 1) {
            printf("Entrada inválida.\n");
            free(v);
            return 1;
        }

        getchar();
    }

    qsort(v, n, sizeof(Estudiante), cmp_prom_desc);

    printf("\n--- Top 3 estudiantes por promedio ---\n");
    for (size_t i = 0; i < n && i < 3; i++) {
        printf("%s, Edad: %d, Promedio: %.2f\n", v[i].nombre, v[i].edad, v[i].promedio);
    }

    char clave[40];
    printf("\nIngrese un nombre para buscar: ");
    fgets(clave, 40, stdin);
    size_t len = strlen(clave);
    if (len > 0 && clave[len - 1] == '\n') clave[len - 1] = '\0';

    int idx = buscar_nombre(v, n, clave);
    if (idx != -1) {
        printf("Estudiante encontrado: %s, Edad: %d, Promedio: %.2f\n",
               v[idx].nombre, v[idx].edad, v[idx].promedio);
    } else {
        printf("Estudiante no encontrado.\n");
    }

    free(v);
    return 0;
}
// ejercicio 6
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nodo {
    int x;
    struct Nodo *sig;
} Nodo;

void push_front(Nodo **head, int val) {
    Nodo *nuevo = malloc(sizeof(Nodo));
    if (!nuevo) {
        printf("Error de memoria.\n");
        exit(1);
    }
    nuevo->x = val;
    nuevo->sig = *head;
    *head = nuevo;
}

void push_back(Nodo **head, int val) {
    Nodo *nuevo = malloc(sizeof(Nodo));
    if (!nuevo) {
        printf("Error de memoria.\n");
        exit(1);
    }
    nuevo->x = val;
    nuevo->sig = NULL;

    if (!*head) {
        *head = nuevo;
    } else {
        Nodo *ptr = *head;
        while (ptr->sig) ptr = ptr->sig;
        ptr->sig = nuevo;
    }
}

void pop_front(Nodo **head) {
    if (!*head) return;
    Nodo *tmp = *head;
    *head = (*head)->sig;
    free(tmp);
}

size_t size(Nodo *head) {
    size_t count = 0;
    while (head) {
        count++;
        head = head->sig;
    }
    return count;
}

void clear(Nodo **head) {
    while (*head) pop_front(head);
}

void print_list(Nodo *head) {
    while (head) {
        printf("%d ", head->x);
        head = head->sig;
    }
    printf("\n");
}

int main() {
    Nodo *lista = NULL;
    char cmd[10];
    int val;

    printf("Ingrese comandos (pf x, pb x, pop, fin):\n");
    while (1) {
        if (scanf("%s", cmd) != 1) break;

        if (strcmp(cmd, "pf") == 0) {
            if (scanf("%d", &val) != 1) break;
            push_front(&lista, val);
        } else if (strcmp(cmd, "pb") == 0) {
            if (scanf("%d", &val) != 1) break;
            push_back(&lista, val);
        } else if (strcmp(cmd, "pop") == 0) {
            pop_front(&lista);
        } else if (strcmp(cmd, "fin") == 0) {
            break;
        } else {
            printf("Comando inválido.\n");
        }
    }

    printf("Lista final: ");
    print_list(lista);

    clear(&lista);
    return 0;
}
// ejercicio 7
#include <stdio.h>
#include <stdlib.h>

int doble(int x) {
    return 2 * x;
}

int cuadrado(int x) {
    return x * x;
}

void aplicar(int *a, size_t n, int (*op)(int)) {
    for (size_t i = 0; i < n; i++) {
        a[i] = op(a[i]);
    }
}

int main() {
    size_t n;
    printf("Ingrese el tamaño del arreglo: ");
    scanf("%zu", &n);

    int *arr = malloc(n * sizeof(int));
    if (!arr) {
        printf("Error de memoria.\n");
        return 1;
    }

    printf("Ingrese %zu enteros separados por espacio:\n", n);
    for (size_t i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    int opcion;
    printf("Seleccione operación a aplicar:\n");
    printf("1 -> Doble\n");
    printf("2 -> Cuadrado\n");
    printf("Opción: ");
    scanf("%d", &opcion);

    if (opcion == 1) {
        aplicar(arr, n, doble);
    } else if (opcion == 2) {
        aplicar(arr, n, cuadrado);
    } else {
        printf("Opción inválida.\n");
        free(arr);
        return 1;
    }

    printf("Arreglo resultante: ");
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}
