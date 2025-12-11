#include <iostream>
#include <cmath>

const int MAX_POINTS = 50000;

using namespace std;

double f(double x, double y, double dy){
    return (y + dy + exp(x))/3.0;
}

// double find_d2y(double x, double y, double dy){
//     return x*y - dy;
// }


void RungeKutta2_adapt(double, double, double, double, double&, double, double[], double[], double[], int&);
void PrintRes(double[], double[], double[], double, int);

int main()
{
    cout << fixed;
    cout.precision(9);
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
    
    RungeKutta2_adapt(x_begin, x_end, y_0, dy_0, h, epsilon, x, y, dy, count);
    PrintRes(x, y, dy, h, count);
    
    return 0;
}

void RungeKutta2_adapt(double x_begin, double x_end, double y0, double dy0, double& h, double epsilon, double x_values[], double y_values[], double dy_values[], int &x_counter){
    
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
            
            derivatives[0] = previous_y[1];
            derivatives[1] = f(x, previous_y[0], previous_y[1]);
            
            double y_pred = previous_y[0] + h*derivatives[0];
            double dy_pred = previous_y[1] + h*derivatives[1];
            
            derivatives_next[0] = dy_pred;
            derivatives_next[1] = f(x+h, y_pred, dy_pred);
            
            current_y[0] = previous_y[0] + 0.5 * h * (derivatives[0] + derivatives_next[0]);
            current_y[1] = previous_y[1] + 0.5 * h * (derivatives[1] + derivatives_next[1]);
            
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
                    if(diff >= 2.0 * epsilon){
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
        cout << "y' = " << dy[i] << "   ";
        cout << endl;
    }
    cout << "Endstep: " << h << endl;
}
