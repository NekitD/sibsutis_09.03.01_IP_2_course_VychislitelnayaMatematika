#include <iostream>
#include <cmath>

const int MAX_POINTS = 10000;

using namespace std;

double f(double x, double y, double dy){
    return (y + dy + exp(x))/3.0;
}

// double find_d2y(double x, double y, double dy){
//     return x*y - dy;
// }


void RungeKutta4_adapt(double, double, double, double, double&, double, double[], double[], double[], int&);
void PrintRes(double[], double[], double[], double, int);

int main()
{
    cout << fixed;
    cout.precision(12);
    double x_begin = 0.0, x_end = 1.0, h = 0.1, epsilon = 1e-8;
    double y_0 = 1.0, dy_0 = 1.0;
    cout << "f(x,y) = (y + y' + e^x)/3" << endl;
    cout << "y'' = x*y - y'" << endl;
    cout << "\nInput x_begin: ";
    cin >> x_begin;
    cout << "\nInput x_end: ";
    cin >> x_end;
    cout << "\nInput epsilon: ";
    cin >> epsilon;
    
    double x[MAX_POINTS], y[MAX_POINTS], dy[MAX_POINTS];
    int count = 0;
    
    RungeKutta4_adapt(x_begin, x_end, y_0, dy_0, h, epsilon, x, y, dy, count);
    PrintRes(x, y, dy, h, count);
    
    return 0;
}

void RungeKutta4_adapt(double x_begin, double x_end, double y0, double dy0, double& h, double epsilon, double x_values[], double y_values[], double dy_values[], int &x_counter){
    
    double first_y[MAX_POINTS][2];
    double corrected_y[MAX_POINTS][2];
    
    double current_y[2], previous_y[2];
    double derivatives[2], derivatives_next[2];
    
    int correctionSteps = 2;
    
    while(1){
        int idx = 0;
        double x = x_begin;
        current_y[0] = y0;
        current_y[1] = dy0;
        for(int i = 0; i < MAX_POINTS; i++){
            first_y[i][0] = corrected_y[i][0];
            first_y[i][1] = corrected_y[i][1];
        }
        while((x <= x_end + epsilon) && (idx < MAX_POINTS)){
            if(x > x_end){
                x = x_end;
            }
            x_values[idx] = x;
            corrected_y[idx][0] = current_y[0];
            corrected_y[idx][1] = current_y[1];
            
            previous_y[0] = current_y[0];
            previous_y[1] = current_y[1];
            
            double k1_y = previous_y[1];
            double k1_dy = f(x, previous_y[0], previous_y[1]);
            
            double k2_y = previous_y[1] + 0.5 * h * k1_dy;
            double k2_dy = f(x + 0.5 * h, previous_y[0] + 0.5 * h * k1_y, previous_y[1] + 0.5 * h * k1_dy);
            
            double k3_y = previous_y[1] + 0.5 * h * k2_dy;
            double k3_dy = f(x + 0.5 * h, previous_y[0] + 0.5 * h * k2_y, previous_y[1] + 0.5 * h * k2_dy);
            
            double k4_y = previous_y[1] + h * k3_dy;
            double k4_dy = f(x + h, previous_y[0] + h * k3_y, previous_y[1] + h * k3_dy);
            
            current_y[0] = previous_y[0] + (h / 6.0)*(k1_y + 2 * k2_y + 2 * k3_y + k4_y);
            current_y[1] = previous_y[1] + (h / 6.0)*(k1_dy + 2 * k2_dy + 2 * k3_dy + k4_dy);
            
            x += h;
            idx++;
        }
        
        x_counter = idx;
        correctionSteps--;
        // h /= 2.0;
        
        bool epsilon_met = true;
        
        if(correctionSteps <= 0){
            for(int i = 0; i < x_counter/2; i++){
                for(int j = 0; j < 2; j++){
                    double diff = fabs(first_y[i][j] - corrected_y[i*2][j]);
                    if(diff >= epsilon){
                        epsilon_met = false;
                        break;
                    }
                }
                if(!epsilon_met){
                    break;
                }
            }
            if(epsilon_met){
                for(int i = 0; i < x_counter; i++){
                    y_values[i] = corrected_y[i][0];
                    dy_values[i] = corrected_y[i][1];
                }
                return;
            }
        }
        h /= 2.0;
    }
}

void PrintRes(double x[], double y[] , double dy[], double h, int counter){
    double step;
    if(counter > 2){
        step = x[2] - x[1];
    } else {
        step = 0.0;
    }
    cout << endl;
    for(int i = 0; i < counter; i++){
        cout << "   x = " << x[i] << "     ";
        cout << "y = " << y[i] << "     ";
        cout << "y' = " << dy[i] << "       ";
        cout << "h = " << h << "       ";
        cout << endl;
    }
}