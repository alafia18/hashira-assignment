#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <sstream>

// Structure to hold polynomial data
struct PolynomialData {
    std::vector<double> coefficients;
    double x_value;
    // C will be calculated
};

// Function to evaluate polynomial at a given x
double evaluatePolynomial(const std::vector<double>& coefficients, double x) {
    double result = 0.0;
    for (size_t i = 0; i < coefficients.size(); ++i) {
        result += coefficients[i] * std::pow(x, i);
    }
    return result;
}

// Function to find the value of C using direct evaluation
double findCValue(const PolynomialData& data, double target_y = 0.0) {
    // For a polynomial: a_0 + a_1*x + a_2*x^2 + ... + a_n*x^n + C = target_y
    // C = target_y - (a_0 + a_1*x + a_2*x^2 + ... + a_n*x^n)
    double polynomial_value = evaluatePolynomial(data.coefficients, data.x_value);
    return target_y - polynomial_value;
}

// Function to display the polynomial equation
std::string getPolynomialEquation(const std::vector<double>& coefficients, double c_value) {
    std::string equation = "f(x) = ";
    bool first_term = true;
    
    for (size_t i = 0; i < coefficients.size(); ++i) {
        double coef = coefficients[i];
        if (coef == 0) continue; // Skip zero coefficients
        
        if (!first_term) {
            equation += (coef > 0) ? " + " : " - ";
        } else if (coef < 0) {
            equation += "-";
        }
        
        double abs_coef = std::abs(coef);
        if (abs_coef != 1 || i == 0) {
            equation += std::to_string(abs_coef);
        }
        
        if (i > 0) {
            equation += "x";
            if (i > 1) {
                equation += "^" + std::to_string(i);
            }
        }
        
        first_term = false;
    }
    
    // Add the C value
    if (c_value != 0) {
        if (c_value > 0) {
            equation += " + " + std::to_string(c_value);
        } else {
            equation += " - " + std::to_string(std::abs(c_value));
        }
    }
    
    return equation;
}

int main() {
    try {
        // Manually set the coefficients from the polynomial_roots_solver output
        PolynomialData data;
        
        // Coefficients from the polynomial equation in polynomial_output.txt
        // P(x) = -14036936638744448294529340402685401732506178670681753097984124872892857141512497592624087261189281368466891312776439855579136 + 14242664867710141722070148168049113632695228554411152501373367127993306429782648009744915513519790500480024576x - 137476299561208147631903162585226052915865284077576532945227768859875990061047062105948160000x^2 + 407760892192124087274852371284981989891253062991596304184656182049327022080x^3 - 410277438463095472598727988183569792057954421504852623360x^4 + 146540352075038444496452824310596239360x^5 - 20682138331967373312x^6 + x^7
        data.coefficients = {
            -14036936638744448294529340402685401732506178670681753097984124872892857141512497592624087261189281368466891312776439855579136.0,
            14242664867710141722070148168049113632695228554411152501373367127993306429782648009744915513519790500480024576.0,
            -137476299561208147631903162585226052915865284077576532945227768859875990061047062105948160000.0,
            407760892192124087274852371284981989891253062991596304184656182049327022080.0,
            -410277438463095472598727988183569792057954421504852623360.0,
            146540352075038444496452824310596239360.0,
            -20682138331967373312.0,
            1.0
        };
        
        // Calculate C value for each root from polynomial_output.txt
        std::vector<double> roots = {
            995085094601491.0,
            320923294898495900.0,
            196563650089608567.0,
            1016509518118225951.0,
            3711974121218449851.0,
            8262650902798790847.0,
            7172521759749202275.0,
            -1357032052919294591.0
        };
        
        std::cout << "Calculating C values for each root:" << std::endl;
        for (size_t i = 0; i < roots.size(); ++i) {
            data.x_value = roots[i];
            double c_value = findCValue(data);
            std::cout << "Root " << i+1 << " (" << roots[i] << "): C = " << c_value << std::endl;
        }
        
        // Find the root where P(x) = 0 from polynomial_output.txt
        // P(8.26265e+18) = 0
        data.x_value = 8262650902798790847.0;
        double c_value = findCValue(data);
        std::cout << "\nFor the root where P(x) = 0 (8262650902798790847): C = " << c_value << std::endl;
        
        // Display the polynomial equation with the C value
        std::string equation = getPolynomialEquation(data.coefficients, c_value);
        std::cout << "Polynomial equation with C: " << equation << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}