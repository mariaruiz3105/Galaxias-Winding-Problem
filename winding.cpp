#include <iostream>
#include <cmath>
#include <fstream>
#include <random>
#include <iomanip>

using namespace std;

//para el caso en el que he tenido en cuenta la masa total de la región central, poner M_sag=1.0e11*M_sol; iteraciones_totales=300000; guardar_cada=500
const int N=4000; //num estrellas
const int iteraciones_totales=660000;
const int guardar_cada=1000;


const double G=6.67430e-11;
const double M_sol=1.99e30;
const double M_sag=4.15e6*M_sol;
const double c=8.0*3.086e19; //8 kpc en metros

const double t0=sqrt((G*M_sag)/pow(c,3));

// Paso de tiempo: 0.05 millones de años por iteración
const double dt=0.05e6;
const double h =(dt*365.25*24*3600)*t0;


double x[N], y[N];
double vx[N], vy[N];
double ax[N], ay[N];


//funciones para calcular aceleración y energía
void calcular_aceleracion(){
    for (int i=0; i<N; i++){
        double r_cuadrado=x[i]*x[i]+y[i]*y[i];
        double r_cubo=pow(r_cuadrado, 1.5);

        //para evitar dividir por cero
        if (r_cuadrado<1e-6){
            r_cubo=1e-6;
        }
        ax[i]=-x[i]/r_cubo;
        ay[i]=-y[i]/r_cubo;
    }
}



double calcular_energia_total(){
    double e_cinetica=0.0;
    double e_potencial=0.0;

    for (int i=0; i<N; i++){
        double v2=vx[i]*vx[i] +vy[i]*vy[i];
        double r=sqrt(x[i]*x[i] +y[i]*y[i]);
        
        e_cinetica +=0.5*v2;
        e_potencial -=1.0/r; 
    }

    return e_cinetica + e_potencial;
}




int main(){
    int i;
    //generador de numeros aleatorios
    random_device rd;
    mt19937 gen(rd());

    uniform_real_distribution<> dist_r(0.2, 2.5);
    normal_distribution<> dist_disp(0.0, 0.6);


    //condiciones iniciales
    //hacemos una espiral logarítmica r=a*e^(b theta) y luego le añado dispersión
    double a=0.1; //distancia inicial
    double b=-0.20; //lo que se abre la espiral, el signo menos significa sentido horario
    double theta, theta0, radio_inicial, radio;

    for (i=0; i<N; i++){
        //elegimos radio al azar y calculamos el ángluo correspondiente r=a*e^(b*theta) entonces theta=ln(radio/a)/b
        radio=dist_r(gen);
        theta0=log(radio/a)/b;

        //ángulo real =ángulo ideal + ruido
        theta=theta0 + dist_disp(gen);

        if (i>=N/2){
            theta += M_PI; //si es la segunda mitad de estrellas las ponemos en el brazo opuesto, +180 grados
        }
        x[i]=radio*cos(theta);
        y[i]=radio*sin(theta);

        double v_mod=sqrt(1.0/radio);
        vx[i]=-v_mod*sin(theta);
        vy[i]= v_mod*cos(theta);
    }

    calcular_aceleracion();
    double E0=calcular_energia_total();

    ofstream archivo("galaxias_winding.dat");
    ofstream archivo_E("energias_winding.dat");
    archivo_E<< fixed << setprecision(10) << E0<< "\n";



    //algoritmo verlet
    for (int paso=0; paso<iteraciones_totales; paso++){
        
        if (paso % guardar_cada ==0){
            for (i=0; i<N; i++){
                archivo<< x[i] <<" "<< y[i] <<"\n";
            }
            archivo <<"\n\n";

            double E_total=calcular_energia_total();
            cout<< "Paso: " << paso << " | Energia: " << E_total <<endl;
            archivo_E << fixed << setprecision(10) << E_total<<"\n";
        }

        // Verlet: Paso 1 (Posiciones y velocidad media)
        for (int i=0; i<N; i++){
            x[i] += vx[i]*h + 0.5*ax[i]*h*h;
            y[i] += vy[i]*h + 0.5*ay[i]*h*h;
            
            vx[i] += 0.5*ax[i]*h;
            vy[i] += 0.5*ay[i]*h;
        }

        // Verlet: Paso 2 (Nueva aceleración)
        calcular_aceleracion();

        // Verlet: Paso 3 (Velocidades finales)
        for (int i=0; i<N; i++){
            vx[i] += 0.5*ax[i]*h;
            vy[i] += 0.5*ay[i]*h;
        }
    }

    archivo.close();
    return 0;
}




