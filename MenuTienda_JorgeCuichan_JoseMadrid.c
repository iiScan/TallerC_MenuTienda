/* TRABAJO 5 DE ABRIL DEL 2026
ELABORADO POR: JOSE ALFONSO MADRID Y JORGE CUICHAN
OBJETIVO:Reforzar el conocimiento adquirido durante la 
materia de Algoritmos sobre programación en C.
TUTOR GUIA: CARLOS GUAITA                       */


#include <stdio.h>
#include <string.h>

int main() {
    // 1. Declaracion de variables
    char id[20];
    char nombre[50];
    int stock = 0;
    float precio_unitario = 0;
    float ganancias_totales = 0;
    int producto_registrado = 0; 
    int opcion, aux, cantidad;
    float descuento, precio_final, subtotal;


    //2. ELABORACION DEL MENU
    do {
        printf("\n\t=== SISTEMA DE GESTION DE INVENTARIO ===\n");
        printf("\t1. Registrar producto inicial\n");
        printf("\t2. Vender producto\n");
        printf("\t3. Reabastecer stock\n");
        printf("\t4. Consultar informacion del producto\n");
        printf("\t5. Ver ganancias totales\n");
        printf("\t6. Salir\n");
        //3. CONTROLADOR DE OPCIONES
        do {
            printf("\nSeleccione una opcion: ");
            aux = scanf("%d", &opcion);
            while(getchar() != '\n');
            
            if (aux != 1 || opcion < 1 || opcion > 6) {
                printf("\t[!] Opcion no valida. Ingrese un numero entre 1 y 6.\n");
            }
        } while (aux != 1 || opcion < 1 || opcion > 6);
        // 4. FUNCIONAMIENTO DE CADA APARTADO
        switch (opcion) {
            case 1:
                printf("\n\t--- REGISTRO DE PRODUCTO ---\n");
                printf("Ingrese el ID del producto: ");
                fgets(id, sizeof(id), stdin);
                id[strcspn(id, "\n")] = '\0';

                printf("Ingrese el nombre del producto: ");
                fgets(nombre, sizeof(nombre), stdin);
                nombre[strcspn(nombre, "\n")] = '\0';

                // FUNCIONAMINTO PARA STOCK INICIAL
                do {
                    printf("Ingrese la cantidad inicial en stock: ");
                    aux = scanf("%d", &stock);
                    while(getchar() != '\n');
                    if (aux != 1 || stock < 0) {
                        printf("\t[!] Stock invalido. Debe ser un numero mayor o igual a 0.\n");
                    }
                } while (aux != 1 || stock < 0);

                // FUNCIONAMINTO PARA PRECIO UNITARIO
                do {
                    printf("Ingrese el precio unitario ($): ");
                    aux = scanf("%f", &precio_unitario);
                    while(getchar() != '\n');
                    if (aux != 1 || precio_unitario <= 0) {
                        printf("\t[!] Precio invalido. Debe ser un numero mayor a 0.\n");
                    }
                } while (aux != 1 || precio_unitario <= 0);

                producto_registrado = 1;
                printf("\n\t[+] Producto registrado con exito.\n");
                break;

            case 2:
                if (!producto_registrado) {
                    printf("\n\t[!] Error: Primero debe registrar un producto (Opcion 1).\n");
                    break;
                }

                printf("\n\t--- VENDER PRODUCTO ---\n");
                
                // FUNCIONAMINTO PARA APARTADO DE VENTAS
                do {
                    printf("Ingrese la cantidad a vender: ");
                    aux = scanf("%d", &cantidad);
                    while(getchar() != '\n');
                    if (aux != 1 || cantidad <= 0) {
                        printf("\t[!] Cantidad invalida. Debe ser mayor a 0.\n");
                    }
                } while (aux != 1 || cantidad <= 0);

                // FUNCIONAMINTO PARA APARTADO DE STOCK
                if (cantidad > stock) {
                    printf("\n\t[!] Stock insuficiente. Solo quedan %d unidades disponibles.\n", stock);
                } else {
                    // DESCUENTO
                    do {
                        printf("Ingrese porcentaje de descuento (0 a 100): ");
                        aux = scanf("%f", &descuento);
                        while (getchar() != '\n');
                        if (aux != 1 || descuento < 0 || descuento > 100) {
                            printf("\t[!] Descuento invalido. Ingrese un valor entre 0 y 100.\n");
                        }
                    } while (aux != 1 || descuento < 0 || descuento > 100);
     
                    // CALCULOS NECESARIOS
                    precio_final = precio_unitario * (1.0f - (descuento / 100.0f));
                    subtotal = cantidad * precio_final;
                    
                    // ACTUALIZACION DE VARIABLES
                    stock -= cantidad;
                    ganancias_totales += subtotal;
                        
                    printf("\n\t[+] Venta realizada con exito.\n");
                    printf("\tProducto:\t%s\n", nombre);
                    printf("\tUnidades:\t%d\n", cantidad);
                    printf("\tTotal cobrado:\t$%.2f\n", subtotal);
                    printf("\tStock restante:\t%d\n", stock);
                }
                break;

            case 3:
                if (!producto_registrado) {
                    printf("\n\t[!] Error: Primero debe registrar un producto (Opcion 1).\n");
                    break;
                }

                printf("\n\t--- REABASTECER STOCK ---\n");
                do {
                    printf("Ingrese la cantidad de unidades a agregar: ");
                    aux = scanf("%d", &cantidad);
                    while(getchar() != '\n');
                    if (aux != 1 || cantidad <= 0) {
                        printf("\t[!] Cantidad invalida. Debe ser mayor a 0.\n");
                    }
                } while (aux != 1 || cantidad <= 0);
                
                stock += cantidad;
                printf("\n\t[+] Stock actualizado con exito. Nuevo stock: %d unidades.\n", stock); 
                break;

            case 4:
                if (!producto_registrado) {
                    printf("\n\t[!] Error: No hay ningun producto registrado en el sistema.\n");
                    break;
                }
                
                printf("\n\t--- INFORMACION DEL PRODUCTO ---\n");
                printf("\tID:\t\t%s\n", id);
                printf("\tNombre:\t\t%s\n", nombre);
                printf("\tStock actual:\t%d unidades\n", stock);
                printf("\tPrecio Unit.:\t$%.2f\n", precio_unitario);
                break;

            case 5:
                printf("\n\t--- REPORTE FINANCIERO ---\n");
                printf("\tGanancias acumuladas hasta el momento: $%.2f\n", ganancias_totales);
                break;

            case 6:
                printf("\n\tSaliendo del sistema de gestion... ¡Hasta pronto!\n");
                break;
        }

    } while (opcion != 6);

    return 0;
}