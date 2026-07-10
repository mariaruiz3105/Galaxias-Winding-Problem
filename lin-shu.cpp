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
double x_sol, y_sol, vx_sol, vy_sol, ax_sol, ay_sol;

//funciones para calcular aceleración y energía
void calcular_aceleracion(){
    for (int i=0; i<N; i++){
        double r_cuadrado=x[i]*x[i] +y[i]*y[i];
        double r_cubo=pow(r_cuadrado, 1.5);

        //para evitar dividir por cero
        if (r_cuadrado<1e-6){
            r_cubo=1e-6;
        }
        ax[i]=-x[i]/r_cubo;
        ay[i]=-y[i]/r_cubo;
    }

    //para el Sol
    double r_cuadrado_sol =x_sol*x_sol +y_sol*y_sol;
    double r_cubo_sol=pow(r_cuadrado_sol, 1.5);
    if (r_cuadrado_sol<1e-6){
        r_cubo_sol=1e-6;
    }
    ax_sol=-x_sol/r_cubo_sol;
    ay_sol=-y_sol/r_cubo_sol;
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
    
    //parámetros elipses
    double epsilon=0.3; //excentricidad
    double a_min=0.2; // semieje mayor mínimo
    double a_max=2.5; // semieje mayor máximo
    double k=2.5; //k es cuánto rotan las elipses al alejarse
 
    uniform_real_distribution<> dist_a(a_min, a_max);
    uniform_real_distribution<> dist_theta(0.0, 2.0*M_PI);

    double a, theta, delta, r,p,v_r,v_t;
    
    for (i=0; i<N; i++){
        //semieje mayor y theta aleatorio
        a=dist_a(gen);
        theta=dist_theta(gen); 

        //orientación elipse
        delta=k*a; 
        
        if (i >= N/2){
            delta += M_PI; //si es la segunda mitad de estrellas las ponemos en el brazo opuesto, +180 grados
        }

        p=a*(1.0 - epsilon*epsilon); 
        r=p/(1.0 +epsilon*cos(theta+delta)) ;

        x[i]=r*cos(theta);
        y[i]=r*sin(theta);


        v_r=sqrt(1.0/p)*epsilon*sin(theta+delta);
        v_t=sqrt(1.0*p)/r;


        vx[i]=v_r*cos(theta) - v_t*sin(theta) ;
        vy[i]=v_r*sin(theta) +v_t *cos(theta);
    }
 
    //cálculos para el Sol, en y=0 (theta=0) y con semieje mayor a=1.0
    double a_sol, theta_sol, delta_sol, r_sol,p_sol,v_r_sol,v_t_sol;

    a_sol=1.0;
    theta_sol=0.0;
    delta_sol=k*a_sol;

    p_sol=a_sol*(1.0 - epsilon*epsilon); 
    r_sol=p_sol/(1.0 +epsilon*cos(theta_sol+delta_sol)) ;

    x_sol=r_sol*cos(theta_sol);
    y_sol=r_sol*sin(theta_sol);
    
    v_r_sol=sqrt(1.0/p_sol)*epsilon*sin(theta_sol+delta_sol);
    v_t_sol=sqrt(1.0*p_sol)/r_sol;
    
    vx_sol=v_r_sol*cos(theta_sol) - v_t_sol*sin(theta_sol) ;
    vy_sol=v_r_sol*sin(theta_sol) +v_t_sol *cos(theta_sol);


    //cálculo analítico periodo
    double T_adimensional=2.0*M_PI*sqrt(a_sol*a_sol*a_sol);
    double T_anal=(T_adimensional/t0)/(365.25*24*3600*1e6);



    calcular_aceleracion();
    double E0=calcular_energia_total();

    ofstream archivo("galaxias_linshu.dat");
    ofstream archivo_E("energias_linshu.dat");
    ofstream archivo_T("periodio.dat");
    archivo_T<< "Periodo analítico: " << fixed << setprecision(10) << T_anal << "\n";
    archivo_E<< fixed << setprecision(10) << E0<< "\n";

    // Variables para el periodo
    double y_anterior=y_sol;
    bool primera_vuelta=false;
    double periodo_final=0.0;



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

        x_sol += vx_sol*h + 0.5*ax_sol*h*h;
        y_sol += vy_sol*h + 0.5*ay_sol*h*h;
        vx_sol += 0.5*ax_sol*h;
        vy_sol += 0.5*ay_sol*h;

        // Verlet: Paso 2 (Nueva aceleración)
        calcular_aceleracion();

        //Periodo (Cruce eje Y=0)
        if (!primera_vuelta && y_anterior<0 && y_sol>=0 || y_sol==0){
            primera_vuelta=true;
            cout << "\n>>> feliz año galáctico!!" << endl;
            periodo_final=(paso*dt)/1e6;
            cout << "Periodo: " << periodo_final << " Myr" <<endl;
        }
        y_anterior =y_sol;

        // Verlet: Paso 3 (Velocidades finales)
        for (int i=0; i<N; i++){
            vx[i] += 0.5*ax[i]*h;
            vy[i] += 0.5*ay[i]*h;
        }
        vx_sol += 0.5*ax_sol*h;
        vy_sol += 0.5*ay_sol*h;
    }

    if (!primera_vuelta){
        cout <<"Pon más iteraciones"<<endl;
    }
    archivo_T << "Periodo simulación: " << fixed << setprecision(10) << periodo_final << "\n";
    archivo.close();
    archivo_E.close();
    archivo_T.close();
    return 0;
}