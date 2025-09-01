#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>
#include <sstream>
#include <map>
#include <algorithm>

// Function to convert a number from any base to decimal
long long convertToDecimal(const std::string& value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'A' && c <= 'Z') {
            digit = c - 'A' + 10;
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 10;
        } else {
            throw std::runtime_error("Invalid character in number: " + std::string(1, c));
        }
        
        if (digit >= base) {
            throw std::runtime_error("Digit " + std::to_string(digit) + " is not valid in base " + std::to_string(base));
        }
        
        result = result * base + digit;
    }
    return result;
}

// Simple JSON parser class
class SimpleJsonParser {
private:
    // Helper function to trim whitespace from string
    static std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\n\r");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\n\r");
        return str.substr(first, last - first + 1);
    }
    
    // Helper function to extract value from key-value pair
    static std::string extractValue(const std::string& json, const std::string& key) {
        std::string keyPattern = '"' + key + '"';
        size_t keyPos = json.find(keyPattern);
        
        if (keyPos == std::string::npos) {
            throw std::runtime_error("Key not found: " + key);
        }
        
        size_t colonPos = json.find(':', keyPos);
        if (colonPos == std::string::npos) {
            throw std::runtime_error("Invalid JSON format for key: " + key);
        }
        
        size_t valueStart = json.find_first_not_of(" \t\n\r", colonPos + 1);
        if (valueStart == std::string::npos) {
            throw std::runtime_error("No value found for key: " + key);
        }
        
        char startChar = json[valueStart];
        std::string value;
        
        if (startChar == '{') {
            // Object value
            int braceCount = 1;
            size_t pos = valueStart + 1;
            
            while (pos < json.length() && braceCount > 0) {
                if (json[pos] == '{') braceCount++;
                else if (json[pos] == '}') braceCount--;
                pos++;
            }
            
            if (braceCount != 0) {
                throw std::runtime_error("Unbalanced braces in object for key: " + key);
            }
            
            value = json.substr(valueStart, pos - valueStart);
        } else if (startChar == '[') {
            // Array value
            int bracketCount = 1;
            size_t pos = valueStart + 1;
            
            while (pos < json.length() && bracketCount > 0) {
                if (json[pos] == '[') bracketCount++;
                else if (json[pos] == ']') bracketCount--;
                pos++;
            }
            
            if (bracketCount != 0) {
                throw std::runtime_error("Unbalanced brackets in array for key: " + key);
            }
            
            value = json.substr(valueStart, pos - valueStart);
        } else if (startChar == '"') {
            // String value
            size_t endQuote = json.find('"', valueStart + 1);
            while (endQuote != std::string::npos && json[endQuote - 1] == '\\') {
                endQuote = json.find('"', endQuote + 1);
            }
            
            if (endQuote == std::string::npos) {
                throw std::runtime_error("Unterminated string for key: " + key);
            }
            
            value = json.substr(valueStart, endQuote - valueStart + 1);
        } else {
            // Number or other value
            size_t valueEnd = json.find_first_of(",}", valueStart);
            if (valueEnd == std::string::npos) {
                valueEnd = json.length();
            }
            
            value = trim(json.substr(valueStart, valueEnd - valueStart));
        }
        
        return value;
    }
    
    // Helper function to parse a JSON object
    static std::map<std::string, std::string> parseObject(const std::string& json) {
        std::map<std::string, std::string> result;
        
        // Find all key-value pairs
        size_t pos = 0;
        while (pos < json.length()) {
            // Find next key
            size_t keyStart = json.find('"', pos);
            if (keyStart == std::string::npos) break;
            
            size_t keyEnd = json.find('"', keyStart + 1);
            if (keyEnd == std::string::npos) break;
            
            std::string key = json.substr(keyStart + 1, keyEnd - keyStart - 1);
            
            // Find colon after key
            size_t colonPos = json.find(':', keyEnd);
            if (colonPos == std::string::npos) break;
            
            // Find value after colon
            size_t valueStart = json.find_first_not_of(" \t\n\r", colonPos + 1);
            if (valueStart == std::string::npos) break;
            
            // Determine value type and find its end
            size_t valueEnd;
            if (json[valueStart] == '{') {
                // Object value
                int braceCount = 1;
                valueEnd = valueStart + 1;
                
                while (valueEnd < json.length() && braceCount > 0) {
                    if (json[valueEnd] == '{') braceCount++;
                    else if (json[valueEnd] == '}') braceCount--;
                    valueEnd++;
                }
            } else if (json[valueStart] == '"') {
                // String value
                valueEnd = json.find('"', valueStart + 1);
                while (valueEnd != std::string::npos && json[valueEnd - 1] == '\\') {
                    valueEnd = json.find('"', valueEnd + 1);
                }
                valueEnd++; // Include the closing quote
            } else {
                // Number or other value
                valueEnd = json.find_first_of(",}", valueStart);
                if (valueEnd == std::string::npos) {
                    valueEnd = json.length();
                }
            }
            
            std::string value = json.substr(valueStart, valueEnd - valueStart);
            result[key] = value;
            
            pos = valueEnd;
        }
        
        return result;
    }
    
public:
    // Parse JSON file and extract root data
    static std::map<std::string, std::map<std::string, std::string>> parseRootData(const std::string& filename, int& n, int& k) {
        std::map<std::string, std::map<std::string, std::string>> rootData;
        std::ifstream file(filename);
        
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + filename);
        }
        
        // Read entire file into string
        std::stringstream buffer;
        buffer << file.rdbuf();
        std::string json = buffer.str();
        
        try {
            // Extract keys object
            std::string keysStr = extractValue(json, "keys");
            auto keysObj = parseObject(keysStr);
            
            // Extract n and k values
            n = std::stoi(keysObj["n"]);
            k = std::stoi(keysObj["k"]);
            
            // Extract root data
            for (int i = 1; i <= n; ++i) {
                std::string rootKey = std::to_string(i);
                try {
                    std::string rootStr = extractValue(json, rootKey);
                    auto rootObj = parseObject(rootStr);
                    
                    // Store the root data
                    std::map<std::string, std::string> root;
                    for (const auto& pair : rootObj) {
                        // Remove quotes if the value is a string
                        std::string value = pair.second;
                        if (value.length() >= 2 && value[0] == '"' && value[value.length() - 1] == '"') {
                            value = value.substr(1, value.length() - 2);
                        }
                        root[pair.first] = value;
                    }
                    rootData[rootKey] = root;
                } catch (const std::exception& e) {
                    // Skip if this root doesn't exist
                    std::cerr << "Warning: Could not parse root " << rootKey << ": " << e.what() << std::endl;
                }
            }
            
        } catch (const std::exception& e) {
            throw std::runtime_error("JSON parsing error: " + std::string(e.what()));
        }
        
        return rootData;
    }
};

// Function to calculate the coefficients of a polynomial given its roots
std::vector<double> calculateCoefficients(const std::vector<double>& roots) {
    int n = roots.size();
    std::vector<double> coeffs(n + 1, 0.0);
    
    // Initialize with the coefficient of the highest degree term
    coeffs[n] = 1.0;
    
    // Calculate coefficients using the Vieta's formulas
    for (int i = 0; i < n; ++i) {
        for (int j = n - 1; j >= 0; --j) {
            coeffs[j] = coeffs[j] - roots[i] * coeffs[j + 1];
        }
    }
    
    return coeffs;
}

// Function to calculate the coefficients of a polynomial of degree k-1 given k roots
std::vector<double> calculatePolynomialFromRoots(const std::vector<double>& roots) {
    int n = roots.size();
    
    // For a polynomial with roots r₁, r₂, ..., rₙ, the polynomial is (x-r₁)(x-r₂)...(x-rₙ)
    // We'll expand this product using the binomial theorem
    
    // Start with P(x) = 1
    std::vector<double> coeffs = {1.0};
    
    // Multiply by each (x-rᵢ) term
    for (double root : roots) {
        // Create the term (x-root)
        std::vector<double> term = {-root, 1.0}; // -root + 1*x
        
        // Multiply the current polynomial by (x-root)
        std::vector<double> result(coeffs.size() + term.size() - 1, 0.0);
        
        for (size_t i = 0; i < coeffs.size(); ++i) {
            for (size_t j = 0; j < term.size(); ++j) {
                result[i + j] += coeffs[i] * term[j];
            }
        }
        
        coeffs = result;
    }
    
    return coeffs;
}

// Function to evaluate a polynomial at a given x
double evaluatePolynomial(const std::vector<double>& coeffs, double x) {
    double result = 0.0;
    int degree = coeffs.size() - 1;
    
    for (int i = 0; i <= degree; ++i) {
        result += coeffs[i] * std::pow(x, i);
    }
    
    return result;
}

// Function to display the polynomial equation
std::string getPolynomialEquation(const std::vector<double>& coeffs) {
    std::string equation = "P(x) = ";
    bool first_term = true;
    int degree = coeffs.size() - 1;
    
    for (int i = 0; i <= degree; ++i) {
        double coef = coeffs[i];
        if (std::abs(coef) < 1e-10) continue; // Skip near-zero coefficients
        
        if (!first_term) {
            equation += (coef > 0) ? " + " : " - ";
        } else if (coef < 0) {
            equation += "-";
        }
        
        double abs_coef = std::abs(coef);
        if (std::abs(abs_coef - 1.0) > 1e-10 || i == 0) {
            // Format the coefficient with precision
            std::ostringstream coef_stream;
            coef_stream.precision(6);
            coef_stream << std::fixed << abs_coef;
            std::string coef_str = coef_stream.str();
            
            // Remove trailing zeros and decimal point if necessary
            coef_str.erase(coef_str.find_last_not_of('0') + 1, std::string::npos);
            if (coef_str.back() == '.') {
                coef_str.pop_back();
            }
            
            equation += coef_str;
        }
        
        if (i > 0) {
            equation += "x";
            if (i > 1) {
                equation += "^" + std::to_string(i);
            }
        }
        
        first_term = false;
    }
    
    if (first_term) {
        equation += "0";
    }
    
    return equation;
}

int main() {
    try {
        // Read root data from JSON file
        std::string filename = "polynomial_input.json";
        std::cout << "Reading polynomial root data from " << filename << "..." << std::endl;
        
        int n, k;
        auto rootData = SimpleJsonParser::parseRootData(filename, n, k);
        
        std::cout << "Number of roots (n): " << n << std::endl;
        std::cout << "Minimum roots required (k): " << k << std::endl;
        
        // Convert roots to decimal and store them
        std::vector<double> roots;
        std::map<int, double> rootMap; // Store roots with their indices
        
        for (const auto& pair : rootData) {
            int rootIndex = std::stoi(pair.first);
            const auto& root = pair.second;
            
            // Use find instead of at to avoid exceptions
            auto baseIt = root.find("base");
            auto valueIt = root.find("value");
            
            if (baseIt == root.end() || valueIt == root.end()) {
                std::cerr << "Warning: Root " << rootIndex << " is missing base or value. Skipping." << std::endl;
                continue;
            }
            
            int base = std::stoi(baseIt->second);
            std::string value = valueIt->second;
            
            long long decimalValue = convertToDecimal(value, base);
            std::cout << "Root " << rootIndex << ": " << value << " (base " << base << ") = " 
                      << decimalValue << " (decimal)" << std::endl;
            
            rootMap[rootIndex] = static_cast<double>(decimalValue);
        }
        
        // Check if we have enough roots
        if (rootMap.size() < k) {
            std::cerr << "Error: Not enough roots provided. Need at least " << k << " roots." << std::endl;
            return 1;
        }
        
        // Select k roots for polynomial calculation
        std::vector<double> selectedRoots;
        int count = 0;
        
        for (const auto& pair : rootMap) {
            if (count < k) {
                selectedRoots.push_back(pair.second);
                count++;
            } else {
                break;
            }
        }
        
        // Calculate coefficients using the selected roots
        std::vector<double> coeffs = calculatePolynomialFromRoots(selectedRoots);
        
        // Display the polynomial equation
        std::string equation = getPolynomialEquation(coeffs);
        std::cout << "\nPolynomial equation: " << equation << std::endl;
        
        // Verify the polynomial by evaluating at each root
        std::cout << "\nVerifying polynomial at each root:" << std::endl;
        for (const auto& pair : rootMap) {
            double root = pair.second;
            double value = evaluatePolynomial(coeffs, root);
            std::cout << "P(" << root << ") = " << value << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}