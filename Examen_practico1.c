#include<stdio.h>
#include<stdlib.h> //Se declara la biblioteca para usar las fucniones de malloc realloc
int main(){
    int num_alumno; //Se declarar las variables
    float *calificaciones; //El puntero en donde se registrara el valor de las calificaciones
    float suma=0; //Variable que suma cuantas calificaciones se tienen
    float promedio; // Variable con la que se registrara el promedio
    int eleccion; //Variable para hacer la seleccion del menu
    printf("Sistema de calificaciones.\n");
    do{ //Un ciclo que evita que seleccionemos un numero negativo en los alumnos
    printf("Cuantos estudiantes quiere registrar.\n");
    scanf("%d",&num_alumno);
    if(num_alumno<0)
    printf("Seleeciona una cantidad positiva");
    }while(num_alumno<0);
    calificaciones=(float*) malloc(num_alumno*sizeof(float)); //Se le da el tamaño de memoria que usara las calificaciones
    if (calificaciones==NULL){ //Se verifica que no tome el valor de NULL
        printf("Ocurrio un error al reservar la memoria\n");
        return 1;
    }
    for(int i=0;i<num_alumno;i++){ // Se empieza el ciclo con el que haremos el llenado de las califiaciones
        printf("Ingrese la calificacion del estudiante %d\n",i+1);
        scanf("%f",&calificaciones[i]);
        suma +=calificaciones[i]; //Un conteo de la suma de las calificaciones
         promedio=suma/num_alumno; //Con el conteo de calificaciones haremos la division con el numero de los alumnos
         printf("Se registraron %d alumnos\n",i+1);
    }
    printf("El promedio de los alumnos es %.2f\n",promedio);
    do{
   //Se creo un menu para poder agregar mas alumnos en caso de ser necesario
    printf("Quieres agregar mas alumnos\n");
    printf("1)Deseo agregar mas alumnos\n");
    printf("2)No quiero agregar mas alumnos\n");
    scanf("%d",&eleccion);
    switch (eleccion) //Se genere un switch para manejar el menu 
    {
    case 1: //En caso de que quiera agregar mas alumnos empieza otro conteo de alumnos y de promedio
    int nuevo_alumno;//
    float *nueva_califiacion;
        printf("Cuantos alumnos quiere agregar\n"); //Se piden el numero de alumnos nuevos 
        scanf("%d",&nuevo_alumno);
        nueva_califiacion=(float*) realloc(calificaciones,(num_alumno+nuevo_alumno)*sizeof(float));//Se agrega mas espacio de reserva de memoria con realloc dependiendo de cuantos alumnos nuevos se ingresen 
        if (nueva_califiacion==NULL){
        printf("Ocurrio un error al reservar la memoria\n");
        return 1;
    }
    calificaciones=nueva_califiacion;//Aqui actualizamos el valor del puntero califiaciones para poder hacer la suma de las nuevas calificaciones 
        for (int i = num_alumno; i < nuevo_alumno+num_alumno; i++){ //Se inicia el nuevo ciclo para llenar las calificaciones nuevas 
            printf("Ingresa las calificaciones del alumno %d\n",i+1);
            scanf("%f",&calificaciones[i]);
            suma +=calificaciones[i];//Se agrega a la suma de alumnos que ya teniamos los nuevos alumnos
        }
        num_alumno=num_alumno+nuevo_alumno; // Se le agregan a la variable de cuantos alumnos los extras que se quieran agregar
        promedio=suma/num_alumno; // Se modifica el valor del promedio 
        printf("Ahora se tienen %d alumnos\n",num_alumno);
        printf("El nuevo promedio es %.2f\n",promedio); //Se imprime el valor del nuevo del promedio 
        break;
    case 2: //Si ya no quiere agregar mas alumnos se da por terminado el programa
    for (int i = 0; i <num_alumno; i++)
    {
        printf("La calificaciones del alumno %d es %.2f\n",i+1,calificaciones[i]);// Aqui se despliegan las calificaciones de todos los alumnos 
    }
    printf("salir del programa\n");
    break;
    default:
    printf("Selecciona una opcion valida 1 o 2\n"); //Opcion en caso de que no se seleccione una opcion valida
        break;
    }
    }while (eleccion!=2); // Al seleccionar la opcion dos el ciclo se detendra
    free(calificaciones); // Se libera el espacio de la memoria por el malloc
    printf("Fin del programa\n"); // Se despide el programa
    return 0;
}