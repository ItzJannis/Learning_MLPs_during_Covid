#include <iostream>
#include <vector>
#include <random>
#include <cstdlib>
#include <cmath>
using namespace std;


default_random_engine generator;
uniform_real_distribution<double> distributionDoubleZeroOne(0.0001,0.9999);
uniform_real_distribution<double> distributionDoublePlusMinusOne(-0.9999,0.9999);

double randomDoubleZeroOne()      { return distributionDoubleZeroOne(generator); }
double randomDoublePlusMinusOne() { return distributionDoublePlusMinusOne(generator); }


template <typename T>
struct Matrix {
  int rows, cols;           //matrix' dimensions
  vector<vector<T> > data;  //"real" matrix

  //default constructor creates 1 by 1 matrix with a 0 in it
  Matrix():
  rows(1), cols(1) {
    for(int i=0; i<this->rows; i++) {
      this->data.push_back(vector<T>());
      for(int j=0; j<this->cols; j++)
        this->data[i].push_back(0);
    }
    cout << "matrix 1x1" << endl;
  }

  //constructor creates r by c matrix with 0's in it
  Matrix(int r, int c):
  rows(r), cols(c) {
    for(int i=0; i<this->rows; i++) {
      this->data.push_back(vector<T>());
      for(int j=0; j<cols; j++)
        this->data[i].push_back(0);
    }
    cout << "matrix " << this->rows << "x" << this->cols << endl;
  }

  //destructor
  ~Matrix() {
    for(int i=0; i<this->data.size(); i++) {
      vector<T>().swap(this->data[i]);
    }
    vector<vector<T> >().swap(this->data);
    cout << "matrix destructed" << endl;
  }


  //filling matrix with random values from I=]-1;1[
  void randomize() {
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] = (T)randomDoubleZeroOne();
  }

  //clones a matrix and returns the copy
  static Matrix* clone(const Matrix& M) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<m->rows; i++)
      for(int j=0; j<m->cols; j++)
        m->data[i][j] = M.data[i][j];
    return m;
  }

  //transposes the matrix rows => columns i.e. [1][2] => [2][1]
  static Matrix* transpose(const Matrix& M) {
    Matrix *m = new Matrix(M.cols, M.rows);
    for(int i=0; i<m->rows; i++)
      for(int j=0; j<m->cols; j++)
        m->data[i][j] = M.data[j][i];
    return m;
  }

  //prints the data into the terminal
  void print() const {
    cout << "data =\n{" << endl;
    for(int i=0; i<this->rows; i++) {
      cout << " [";
      for(int j=0; j<this->cols; j++)
        cout << " " << this->data[i][j] << ",";
      cout << " ]," << endl;
    }
    cout << "}" << endl;
  }

  //adds a number to each element of the matrix directly
  void addNumber(const T& n) {
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] += n;
  }
  void operator +=(const T& n) { addNumber(n); }

  //adds a number to each element of the matrix
  //returns the resulting matrix without changing the original
  static Matrix* addNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; i++)
      for(int j=0; j<M.cols; j++)
        m->data[i][j] = M.data[i][j] + n;
    return m;
  }
  Matrix* operator +(const T& n) { return Matrix::addNumber(*this,n); }

  //subtracts a number to each element of the matrix directly
  void subtractNumber(const T& n) {
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] -= n;
  }
  void operator -=(const T& n) { subtractNumber(n); }

  //subtracts a number to each element of the matrix
  //returns the resulting matrix without changing the original
  static Matrix* subtractNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; i++)
      for(int j=0; j<M.cols; j++)
        m->data[i][j] = M.data[i][j] - n;
    return m;
  }
  Matrix* operator -(const T& n) { return Matrix::subtractNumber(*this,n); }

  //adds another matrix elementwise to the matrix directly
  void addMatrix(const Matrix& M) {
    if (this->rows != M.rows || this->cols != M.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return;
    }
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] += M.data[i][j];
  }
  void operator +=(const Matrix& M) { addMatrix(M); }

  //adds another matrix elementwise to the matrix
  //returns the resulting matrix without changing the original
  static Matrix* addMatrix(const Matrix& A, const Matrix& B) {
    Matrix *m = new Matrix(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return m;
    }
    for(int i=0; i<A.rows; i++)
      for(int j=0; j<A.cols; j++)
        m->data[i][j] = A.data[i][j] + B.data[i][j];
    return m;
  }
  Matrix* operator +(const Matrix& M) { return Matrix::addMatrix(*this,M); }

  //subtracts another matrix elementwise directly to the matrix
  //returns the resulting matrix without changing the original
  void subtractMatrix(const Matrix& M) {
    if (this->rows != M.rows || this->cols != M.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return;
    }
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] -= M.data[i][j];
  }
  void operator -=(const Matrix& M) { subtractMatrix(M); }

  //subtracts another matrix elementwise to the matrix
  //returns the resulting matrix without changing the original
  static Matrix* subtractMatrix(const Matrix& A, const Matrix& B) {
    Matrix *m = new Matrix(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return m;
    }
    for(int i=0; i<A.rows; i++)
      for(int j=0; j<A.cols; j++)
        m->data[i][j] = A.data[i][j] - B.data[i][j];
    return m;
  }
  Matrix* operator -(const Matrix& M) { return Matrix::subtractMatrix(*this,M); }

  //multiplies each element of the matrix with a number directly
  void scaleByNumber(const T& n) {
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        data[i][j] *= n;
  }
  void operator *=(const T& n) { scaleByNumber(n); }

  //multiplies each element of the matrix with a number
  //returns the resulting matrix without changing the original
  static Matrix* scaleByNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; i++)
      for(int j=0; j<M.cols; j++)
        m->data[i][j] = M.data[i][j] * n;
    return m;
  }
  Matrix* operator *(const T& n) { return Matrix::scaleByNumber(*this,n); }

  //multiplies the matrix with another elementwise directly
  void scaleByMatrix(const Matrix& M) {
    if (this->rows != M.rows || this->cols != M.cols) {
      cout << "columns and rows of this must match columns and rows of M." << endl;
      return;
    }
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] *= M.data[i][j];
  }
  void operator *=(const Matrix& M) { scaleByMatrix(M); }

  //multiplies the matrix with another elementwise
  //returns the resulting matrix without changing the original
  static Matrix* scaleByMatrix(const Matrix& A, const Matrix& B) {
    Matrix *m = new Matrix(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return m;
    }
    for(int i=0; i<m->rows; i++)
      for(int j=0; j<m->cols; j++)
        m->data[i][j] = A.data[i][j] * B.data[i][j];
    return m;
  }
  Matrix* operator *(const Matrix& M) { return Matrix::scaleByMatrix(*this,M); }

  //divides each element of the matrix by a number directly
  void divideByNumber(const T& n) {
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] /= n;
  }
  void operator /=(const T& n) { divideByNumber(n); }

  //divides each element of the matrix by a number
  //returns the resulting matrix without changing the original
  static Matrix* divideByNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; i++)
      for(int j=0; j<M.cols; j++)
        m->data[i][j] = M.data[i][j] / n;
    return m;
  }
  Matrix* operator /(const T& n) { return Matrix::divideByNumber(*this,n); }

  //divides each element of the matrix by another elementwise directly
  void divideByMatrix(const Matrix& M) {
    if (this->rows != M.rows || this->cols != M.cols) {
      cout << "columns and rows of this must match columns and rows of M." << endl;
      return;
    }
    for(int i=0; i<this->rows; i++)
      for(int j=0; j<this->cols; j++)
        this->data[i][j] /= M.data[i][j];
  }
  void operator /=(const Matrix& M) { divideByMatrix(M); }

  //divides each element of the matrix by another elementwise
  //returns the resulting matrix without changing the original
  static Matrix* divideByMatrix(const Matrix& A, const Matrix& B) {
    Matrix *m = new Matrix(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return m;
    }
    for(int i=0; i<m->rows; i++)
      for(int j=0; j<m->cols; j++)
        m->data[i][j] = A.data[i][j] / B.data[i][j];
    return m;
  }
  Matrix* operator /(const Matrix& M) { return Matrix::divideByMatrix(*this,M); }

  //performs "real" matrix multiplication of two matricies
  //returns the resulting matrix without changing the originals
  static Matrix* matrixMultiply(const Matrix& A, const Matrix& B) {
    Matrix *m = new Matrix(A.rows, B.cols);
    if (A.cols != B.rows) {
      cout << "columns of A must match rows of B." << endl;
      return m;
    }
    for(int i=0; i<m->rows; i++)
      for(int j=0; j<m->cols; j++) {
        T sum = 0;
        for(int k=0; k<A.cols; k++)
          sum += A.data[i][k] * B.data[k][j];
        m->data[i][j] = sum;
      }
    return m;
  }

  //converts a 1d vector to a matrix without changing the original
  static Matrix* fromVector(const vector<T>& vec) {
    Matrix *m = new Matrix(vec.size(), 1);
    for(int i=0; i<vec.size(); i++)
      m->data[i][0] = vec[i];
    return m;
  }

  //converts a matrix to a 1d vector without changing the original
  static vector<T> toVector(const Matrix& M) {
    vector<T> vec;
    for(int i=0; i<M.rows; i++)
      for(int j=0; j<M.cols; j++)
        vec.push_back(M.data[i][j]);
    return vec;
  }
};


class NeuralNetwork {
  //stores number of nodes per layer => whole structer
  vector<int> numNodes;
  //store weights and biases of each layer
  mutable vector<Matrix<double>*> weights, biases;
  //just for memory management
  mutable bool alreadyDeletedValues;

  //activation functions
  double alpha(const double& x, const string& function) const {
    if(function == "sigmoid") return 1/(1+exp(-x));     //f(x) = 1/(1+e^(-x))
    if(function == "tanh")    return 2/(1+exp(-2*x))-1; //f(x) = 2/(1+e^(-2x))-1
    cout << function << " is not a valid activation function" << endl;
    return 0;
  }

  //activation functions' derivative
  double dAlpha(const double& y, const string& function) const {
    if(function == "sigmoid") return y*(1-y);      //f(x) = x*(1-x)
    if(function == "tanh")    return 1-(pow(y,2)); //f(x) = 1/x^2
    cout << function << " is not a valid activation function" << endl;
    return 0;
  }

  public:
    //learningRate:  rate of changes per tweak => pick a number out of I=]0;infinity[ (only <1 is useful)
    //               (the smaller the learning rate the finer the changes)
    //mutationRate:  chance of mutation for each value
    //mutationRange: range of mutation per value = maximum mutation (+ and -) possible for each value
    double learningRate, mutationRate, mutationRange;
    string activationFunction;
    //number of layers (inputs are not counted)
    int layers;
    //stores values/outputs of each layer
    mutable vector<Matrix<double>*> values;

    //constructor creates based on a vector as structure template
    NeuralNetwork(const vector<int>& nodeVec):
    numNodes(nodeVec), layers(nodeVec.size()-1), activationFunction("sigmoid"),
    learningRate(0.1), mutationRate(0.1), mutationRange(0.1),
    alreadyDeletedValues(false) {
      //initialization of values and weights and biases with randomized values
      this->values.reserve(this->layers+1);
      this->weights.reserve(this->layers);
      this->biases.reserve(this->layers);
      this->values.push_back(new Matrix<double>(this->numNodes[0], 1));
      for(int i=0; i<this->layers; i++) {
        this->values.push_back(new Matrix<double>(numNodes[i+1], 1));
        this->weights.push_back(new Matrix<double>(this->numNodes[i+1], this->numNodes[i]));
        this->biases.push_back(new Matrix<double>(this->numNodes[i+1], 1));
        this->weights[i]->randomize();
        this->biases[i]->randomize();
      }
    }

    ~NeuralNetwork() {
      cout << "NN destructor called" << endl;
      delete this->values[0];
      cout << "destructor 1" << endl;
      for(int i=0; i<this->layers; i++) {
        delete this->values[i+1];
        delete this->weights[i];
        delete this->biases[i];
      }
      cout << "destructor 2" << endl;
      vector<Matrix<double>*>().swap(this->values);
      vector<Matrix<double>*>().swap(this->weights);
      vector<Matrix<double>*>().swap(this->biases);
      cout << "destructor 3" << endl;
    }


    //softmax function: f(x) = e^x/e^[sum] => [sum] = sum of all outputs
    //converts output layer to percentage chances
    //e.g.: [0; 0.5; 1; 1] => [0.0820...; 0.1353...; 0.2231...; 0.2231...]
    static vector<double> softmaxFunction(const vector<double>& V) {
      double sum = 0;
      vector<double> v;
      for(int i=0; i<V.size(); i++)
        sum += V[i];
      for(int i=0; i<V.size(); i++) {
        double x = exp(V[i])/exp(sum);
        v.push_back(x);
      }
      return v;
    }

    //function: f(x) = x/[sum] => [sum] = sum of all outputs
    //converts output layer to percentage chances
    //e.g.: [0; 0.5; 1; 1] => [0.0; 0.2; 0.4; 0.4]
    static vector<double> rawSoftmaxFunction(const vector<double>& V) {
      double sum = 0;
      vector<double> v;
      for(int i=0; i<V.size(); i++)
        sum += V[i];
      for(int i=0; i<V.size(); i++) {
        double x = V[i]/sum;
        v.push_back(x);
      }
      return v;
    }

    //uses to convert outputs to percentage chances for classification
    static vector<double> convertOutputsToChances(const vector<double>& outputs, const string& function) {
      vector<double> chances;
      if(function == "softmax")    chances = NeuralNetwork::softmaxFunction(outputs);
      if(function == "rawSoftmax") chances = NeuralNetwork::rawSoftmaxFunction(outputs);
      return chances;
    }

    //feeds inputs into neural network and calculates outputs
    vector<double> trainFeedForward(const vector<double>& inputVec) const {
      delete this->values[0];
      this->values[0] = Matrix<double>::fromVector(inputVec);
      //looping through each layer
      for(int i=1; i<this->layers+1; i++) {
        //calculating layer's values with weighted sum + bias
        delete this->values[i];
        this->values[i] = Matrix<double>::matrixMultiply(*this->weights[i-1], *this->values[i-1]);
        *this->values[i] += *this->biases[i-1];
        //feeding each value through ativation function
        for(int j=0; j<this->values[i]->rows; j++)
          for(int k=0; k<this->values[i]->cols; k++)
            this->values[i]->data[j][k] = alpha(this->values[i]->data[j][k], this->activationFunction);
      }
      //outputs of output layer = guess of the NeuralNetwork for the given inputs
      return Matrix<double>::toVector(*this->values[this->layers]);
    }

    //trains the neural network by supervised learning
    void train(const vector<double>& inputVec, const vector<double>& targetVec) const {
      //feeding forward the inputs for later improvement
      trainFeedForward(inputVec);
      Matrix<double>* targetMat = Matrix<double>::fromVector(targetVec);
      //stores error per layer
      vector<Matrix<double>*> errors;
      errors.reserve(this->layers);
      //going through the NN layers backwards for optimizing weights and biases
      for(int i=this->layers; i>0; i--) {
        if(i==this->layers) {
          errors[i-1] = *targetMat - *this->values[i];
          delete targetMat;
        }
        else {
          //transposing the weights because of backpropagation
          Matrix<double>* weights_t = Matrix<double>::transpose(*this->weights[i]);
          errors[i-1] = Matrix<double>::matrixMultiply(*weights_t, *errors[i]);
          delete weights_t;
          delete errors[i];
        }
        Matrix<double>* gradient = Matrix<double>::clone(*this->values[i]);
        //feeding each element through the dirivative of the activation function
        for(int j=0; j<gradient->rows; j++)
          for(int k=0; k<gradient->cols; k++)
            gradient->data[j][k] = dAlpha(gradient->data[j][k], this->activationFunction);
        //scaling gradient proportional to their error and by the learning rate
        Matrix<double>* scaledErrors = *errors[i-1] * this->learningRate;
        *gradient *= *scaledErrors;
        delete scaledErrors;
        //transposing the values because of backpropagation and calculating the changes
        Matrix<double>* values_t     = Matrix<double>::transpose(*this->values[i-1]);
        Matrix<double>* deltaWeights = Matrix<double>::matrixMultiply(*gradient, *values_t);
        delete values_t;
        //tweaking weights and biases
        *this->weights[i-1] += *deltaWeights;
        *this->biases[i-1]  += *gradient;
        delete deltaWeights;
        delete gradient;
      }
      delete errors[0];
    }

    //feeds inputs into neural network and calculates outputs
    vector<double> evolveFeedForward(const vector<double>& inputVec) const {
      delete this->values[0];
      this->values[0] = Matrix<double>::fromVector(inputVec);
      //looping through each layer
      for(int i=1; i<this->layers+1; i++) {
        delete values[i];
        //calculating layer's values with weighted sum + bias
        this->values[i] = Matrix<double>::matrixMultiply(*this->weights[i-1], *this->values[i-1]);
        *this->values[i] += *this->biases[i-1];
        //feeding each value through ativation function
        for(int j=0; j<this->values[i]->rows; j++)
          for(int k=0; k<this->values[i]->cols; k++)
            this->values[i]->data[j][k] = alpha(this->values[i]->data[j][k], this->activationFunction);
      }
      this->alreadyDeletedValues = true;
      //outputs of output layer = guess of the NeuralNetwork for the given inputs
      return Matrix<double>::toVector(*this->values[this->layers]);
    }

    //calculates total error of a neural network by adding up output errors for each input and target
    double totalErrorCalc(const vector<vector<double> >& inputs, const vector<vector<double> >& targets) const {
      double totalError = 0;
      for(int i=0; i<inputs.size(); i++) {
        vector<double> nnGuess = evolveFeedForward(inputs[i]);
        double outputError = 0;
        for(int j=0; j<targets[i].size(); j++)
          outputError += abs(targets[i][j] - nnGuess[j]);
        totalError += outputError;
        nnGuess.clear();
      }
      return totalError;
    }

    //calculates maximum error of a neural network
    double maxErrorCalc(const vector<vector<double> >& inputs, const vector<vector<double> >& targets) const {
      double maxError = 0;
      for(int i=0; i<inputs.size(); i++) {
        vector<double> nnGuess = evolveFeedForward(inputs[i]);
        for(int j=0; j<targets[i].size(); j++){
          double outputError = abs(targets[i][j] - nnGuess[j]);
          if(outputError < maxError) maxError = outputError;
        }
        nnGuess.clear();
      }
      return maxError;
    }

    //finds the two best neural networks for a population by comparing the total errors
    //finds the two best neural networks for a population by comparing the total errors
    static vector<NeuralNetwork> findParents(const vector<NeuralNetwork*>  &population,
                                              const vector<vector<double> > &inputs,
                                              const vector<vector<double> > &targets,
                                              const string &errFunc) {
      //initializing dad and mom as first neural networks of population
      NeuralNetwork dad = *population[0];
      NeuralNetwork mom = *population[1];
      double errorDad, errorMom, errorCurrent;
      //making sure dad is the better then mom
      if(errFunc == "totalError") {
         errorDad = dad.totalErrorCalc(inputs, targets);
         errorMom = mom.totalErrorCalc(inputs, targets);
      }
      if(errFunc == "maxError") {
         errorDad = dad.maxErrorCalc(inputs, targets);
         errorMom = mom.maxErrorCalc(inputs, targets);
      }
      if(errorMom < errorDad) {
        NeuralNetwork swap = dad;
        dad = mom;
        mom = swap;
      }
      //looping through whole population
      for(int i=2; i<population.size(); i++) {
        //calculating errror of mom, dad, and current neural network for comparison
        if(errFunc == "totalError") {
          errorDad = dad.totalErrorCalc(inputs, targets);
          errorMom = mom.totalErrorCalc(inputs, targets);
          errorCurrent = population[i]->totalErrorCalc(inputs, targets);
        }
        if(errFunc == "maxError") {
          errorDad = dad.totalErrorCalc(inputs, targets);
          errorMom = mom.totalErrorCalc(inputs, targets);
          errorCurrent = population[i]->totalErrorCalc(inputs, targets);
        }
        //if current neural network is better than dad (so also better than mom):
        //  dad (1st place) becomes mom (2nd place) and current becomes dad (1st place)
        if(errorCurrent < errorDad) {
          mom = dad;
          dad = *population[i];
        }
        //if current neural network is better than mom (and less good than dad):
        //  dad stays and current becomes mom (2nd place)
        else if(errorCurrent < errorMom)
          mom = *population[i];
      }
      vector<NeuralNetwork> parents;
      parents.reserve(2);
      parents.push_back(dad);
      parents.push_back(mom);
      return parents;
    }

    //creates a new neural network with weights and biases equal to the mean values of the two "parents"
    static NeuralNetwork* crossover(const NeuralNetwork& A, const NeuralNetwork& B) {
      cout << "crossover entered" << endl;
      NeuralNetwork *AB = new NeuralNetwork(A.numNodes);
      cout << "AB created" << endl;
      AB->activationFunction = A.activationFunction;
      cout << "AB activationFunction" << endl;
      //looping over every single weight
      for(int i=0; i<AB->weights.size(); i++) {
        cout << "i-loop" << endl;
        cout << "AB->weights.size() = " << AB->weights.size() << endl;
        for(int j=0; j<AB->weights[i]->rows; j++) {
          cout << "j-loop" << endl;
          cout << "AB->weights[i]->rows = " << AB->weights[i]->rows << endl;
          for(int k=0; k<AB->weights[i]->cols; k++) {
            cout << "k-loop" << endl;
            cout << "AB->weights[i]->cols = " << AB->weights[i]->cols << endl;
            cout << "AB->weights[i]->print()" << endl;
            AB->weights[i]->print();
            cout << "A.weights[i]->print()" << endl;
            A.weights[i]->print();
            cout << "B.weights[i]->print()" << endl;
            B.weights[i]->print();
            //AB's weight equals mean of A's and B's weight
            AB->weights[i]->data[j][k] = (A.weights[i]->data[j][k]+B.weights[i]->data[j][k])/2;
          }
        }
      }
      cout << "weights finished" << endl;
      //looping over every single bias
      for(int i=0; i<AB->biases.size(); i++)
        for(int j=0; j<AB->biases[i]->rows; j++)
          for(int k=0; k<AB->biases[i]->cols; k++)
            //AB's weight equals mean of A's and B's bias
            AB->biases[i]->data[j][k] = (A.biases[i]->data[j][k]+B.biases[i]->data[j][k])/2;
      cout << "crossover finished" << endl;
      return AB;
    }

    //mutates a neural network's weights and biases by adding or subtracting a random value
    void mutate() {
      //looping over every single weight
      for(int i=0; i<this->weights.size(); i++)
        for(int j=0; j<this->weights[i]->rows; j++)
          for(int k=0; k<this->weights[i]->cols; k++) {
            //making sure the percentage mutation rate is kept
            double chance = randomDoubleZeroOne();
            if(chance < this->mutationRate)
              //mutating weight by random value from I=]-mutation range; mutation range[
              this->weights[i]->data[j][k] += this->mutationRange * randomDoublePlusMinusOne();
          }
      //looping over every single bias
      for(int i=0; i<this->biases.size(); i++)
        for(int j=0; j<this->biases[i]->rows; j++)
          for(int k=0; k<this->biases[i]->cols; k++) {
            //making sure the percentage mutation rate is kept
            double chance = randomDoubleZeroOne();
            if(chance < this->mutationRate)
              //mutating bias by random value from I=]-mutation range; mutation range[
              this->biases[i]->data[j][k] += this->mutationRange * randomDoublePlusMinusOne();
          }
    }

    //converts the input population based on the two best neural networks in it to a new one by overwriting / deleting the input population
    static void evolveNextGeneration(vector<NeuralNetwork*>& population,
                                     const vector<vector<double> >& input,
                                     const vector<vector<double> >& target,
                                     const double& mutateRate,
                                     const double& mutateRange,
                                     const string& errorCalc) {
      vector<NeuralNetwork> parents = findParents(population, input, target, errorCalc);
      // vector<NeuralNetwork> parents;
      // parents.reserve(2);
      // parents = findParents(population, input, target, errorCalc);
      for(int i=0; i<population.size(); i++) {
        cout << "debug-0" << endl;
        cout << "population.size() = " << population.size() << endl;
        // cout << "population[i]->layers = " << population[i]->layers << endl;
        // cout << "population[i]->values[0]->print()" << endl;
        // population[i]->values[0]->print();
        // delete population[i];
        cout << "debug-1" << endl;
        population[i] = NeuralNetwork::crossover(parents[0], parents[1]);
        cout << "debug-2" << endl;
        // delete parents[0];
        // delete parents[1];
        cout << "debug-3" << endl;
        population[i]->mutationRate  = mutateRate;
        population[i]->mutationRange = mutateRange;
        population[i]->mutate();
        cout << "debug-4" << endl;
      }
      parents.clear();
      cout << "debug-5" << endl;
    }
};



vector<int> nnSetup;
vector<vector<double> > nnInput, nnTarget;
vector<NeuralNetwork*> currentPopulation;
int trainSessions, trainCycles, populationSize, generations, debugOutputs;
double lRate, mRate, mRange;
bool continueTraining  = true;
bool continueEvolution = true;


void xorProblem() {
  nnSetup.clear();
  nnSetup.push_back(2);
  nnSetup.push_back(4);
  nnSetup.push_back(2);
  nnSetup.push_back(1);
  cout << "initialized xor problem" << endl;

  for(int i=0; i<4; i++) {
    vector<double> tempVec;
    nnInput.push_back(tempVec);
    nnTarget.push_back(tempVec);
  }
  nnInput[0].push_back(0.0);
  nnInput[0].push_back(0.0);
    nnTarget[0].push_back(0.0);

  nnInput[1].push_back(0.0);
  nnInput[1].push_back(1.0);
    nnTarget[1].push_back(1.0);

  nnInput[2].push_back(1.0);
  nnInput[2].push_back(0.0);
    nnTarget[2].push_back(1.0);

  nnInput[3].push_back(1.0);
  nnInput[3].push_back(1.0);
    nnTarget[3].push_back(0.0);
}


void testProblem() {
  nnSetup.clear();
  nnSetup.push_back(3);
  nnSetup.push_back(12);
  nnSetup.push_back(12);
  nnSetup.push_back(8);
  nnSetup.push_back(1);
  cout << "initialized test problem" << endl;

  for(int i=0; i<10; i++) {
    vector<double> tempVec;
    nnInput.push_back(tempVec);
    nnTarget.push_back(tempVec);
  }

  nnInput[0].push_back(0.0);
  nnInput[0].push_back(0.0);
  nnInput[0].push_back(0.0);
    nnTarget[0].push_back(0.0);

  nnInput[1].push_back(0.0);
  nnInput[1].push_back(0.0);
  nnInput[1].push_back(1.0);
    nnTarget[1].push_back(0.333333);
  nnInput[2].push_back(0.0);
  nnInput[2].push_back(1.0);
  nnInput[2].push_back(0.0);
    nnTarget[2].push_back(0.333333);
  nnInput[3].push_back(1.0);
  nnInput[3].push_back(0.0);
  nnInput[3].push_back(0.0);
    nnTarget[3].push_back(0.333333);

  nnInput[4].push_back(0.0);
  nnInput[4].push_back(1.0);
  nnInput[4].push_back(1.0);
    nnTarget[4].push_back(0.666666);
  nnInput[5].push_back(1.0);
  nnInput[5].push_back(0.0);
  nnInput[5].push_back(1.0);
    nnTarget[5].push_back(0.666666);

  nnInput[6].push_back(0.0);
  nnInput[6].push_back(1.0);
  nnInput[6].push_back(1.0);
    nnTarget[6].push_back(0.666666);
  nnInput[7].push_back(1.0);
  nnInput[7].push_back(1.0);
  nnInput[7].push_back(0.0);
    nnTarget[7].push_back(0.666666);

  nnInput[8].push_back(1.0);
  nnInput[8].push_back(0.0);
  nnInput[8].push_back(1.0);
    nnTarget[8].push_back(0.666666);

  nnInput[9].push_back(1.0);
  nnInput[9].push_back(1.0);
  nnInput[9].push_back(1.0);
    nnTarget[9].push_back(1.0);
}


void initSetupData() {
  nnInput.clear();
  nnTarget.clear();
  cout << "Which problem do you want to solve?\nchoose from:" << endl;
  cout << "xor (0)" << endl;
  cout << "test (1)" << endl;
  int problemChoice;
  cin >> problemChoice;
  switch (problemChoice) {
    case 0: xorProblem();  break;
    case 1: testProblem(); break;
  }
}


void initTraining() {
  cout << "How many training sessions do you want the nn to have?" << endl;
  cin >> trainSessions;
  cout << "How often do you want the nn to be trained per session?" << endl;
  cin >> trainCycles;
  cout << "Which learning rate do you want the nn to be trained with?" << endl;
  cin >> lRate;
}


void checkContinueTraining() {
  cout << "Do you want to train the NN again? (y/n)" << endl;
  char answer;
  cin >> answer;
  continueTraining = false;
  if(answer == 'y') continueTraining = true;
}


void initPopulation() {
  cout << "How big do you want one population to be? (min. 2)" << endl;
  cin >> populationSize;
}


void initEvolution() {
  cout << "How many generations do you want to be evolved? (min. 1)" << endl;
  cin >> generations;
  cout << "Which mutation rate do you want the population to be evolved with?" << endl;
  cin >> mRate;
  cout << "Which mutation range do you want the population to be evolved with?" << endl;
  cin >> mRange;
  cout << "How many intermediate outputs do you want to be printed out?" << endl;
  cin >> debugOutputs;
}


void checkContinueEvolution() {
  cout << "Do you want to evolve the population again? (y/n)" << endl;
  char answer;
  cin >> answer;
  continueEvolution = false;
  if(answer == 'y') continueEvolution = true;
}

void evolveGuessNN(const NeuralNetwork& NN, const vector<double>& input) {
  vector<double> nnGuess = NN.evolveFeedForward(input);
  cout << "nnGuess = [";
  for(int i=0; i<nnGuess.size(); i++)
    cout << nnGuess[i] << ", ";
  cout << "]\n";
}

void trainGuessNN(const NeuralNetwork& NN, const vector<double>& input) {
  vector<double> nnGuess = NN.trainFeedForward(input);
  cout << "nnGuess = [";
  for(int i=0; i<nnGuess.size(); i++)
    cout << nnGuess[i] << ", ";
  cout << "]\n";
}


void trainNN(const NeuralNetwork& NN) {
  cout << "wait for training..." << endl;
  for(int i=0; i<trainSessions; i++) for(int j=0; j<trainCycles; j++) {
    cout << "cycle " << j+1 << " of session " << i+1 << endl;
    int rInt = (int)(randomDoubleZeroOne() * nnInput.size());
    NN.train(nnInput[rInt], nnTarget[rInt]);
  }
  cout << "nn trained in " << trainSessions
       << " sessions of " << trainCycles
       << " cycles with learning rate of " << NN.learningRate
       << ":" << endl;
}


void trainChosen() {
  NeuralNetwork nn(nnSetup);
  cout << "neural network created" << endl;
  while(continueTraining){
    initTraining();
    nn.learningRate = lRate;
    cout << "before training:" << endl;
    for(int i=0; i<nnInput.size(); i++)
      trainGuessNN(nn, nnInput[i]);
    trainNN(nn);
    for(int i=0; i<nnInput.size(); i++)
      trainGuessNN(nn, nnInput[i]);
    checkContinueTraining();
  }
}


void evolveChosen() {
  initPopulation();
  currentPopulation.reserve(populationSize);
  for(int i=0; i<populationSize; i++)
    currentPopulation.push_back(new NeuralNetwork(nnSetup));
  cout << "population of " << populationSize << " members created" << endl;
  while(continueEvolution) {
    initEvolution();
    for(int i=1; i<=generations; i++) {
      NeuralNetwork::evolveNextGeneration(currentPopulation, nnInput, nnTarget, mRate, mRange, "totalError");
      cout << "generation " << i << " evolved" << endl;
      if(debugOutputs == 0) continue;
      if(i%(generations/(debugOutputs+1)) == 0)
        for(int i=0; i<nnInput.size(); i++)
          evolveGuessNN(*currentPopulation[0], nnInput[i]);
    }
    for(int i=0; i<nnInput.size(); i++)
      evolveGuessNN(*currentPopulation[0], nnInput[i]);
    checkContinueEvolution();
  }
}

void demo() {
  initSetupData();
  char trainOrEvolve;
  cout << "Do you want to train (t) a neural network or to evolve (e) one?" << endl;
  cin >> trainOrEvolve;
  if(trainOrEvolve == 't') trainChosen();
  if(trainOrEvolve == 'e') evolveChosen();
}

int main() {
  cout << "\n\n";

  demo();

  // xorProblem();
  // NeuralNetwork testNN(nnSetup);
  // for(int i=1; i<=5000000; i++) {
  //   Matrix<double> m(4,5);
  //   //vector<double> v;
  //   //vector<double>* p = new vector<double>();
  //   //delete p;
  //   //testNN.train(nnInput[0], nnTarget[0]);
  //   // testNN.evolveFeedForward(nnInput[0]);
  //   // delete testNN.values[testNN.layers];
  //   cout << i << endl;
  // }

  cout << "\n\n";
  return 0;
}
