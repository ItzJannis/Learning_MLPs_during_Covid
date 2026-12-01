#include <iostream>
#include <vector>
#include <random>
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
    for(int i=0; i<this->rows; ++i) {
      this->data.push_back(vector<T>());
      for(int j=0; j<this->cols; ++j)
        this->data[i].push_back(0);
    }
  }

  //constructor creates r by c matrix with 0's in it
  Matrix(int r, int c):
  rows(r), cols(c) {
    for(int i=0; i<this->rows; ++i) {
      this->data.push_back(vector<T>());
      for(int j=0; j<cols; ++j) this->data[i].push_back(0);
    }
  }

  //destructor
  ~Matrix() {
    for(int i=0; i<this->data.size(); ++i)
      vector<T>().swap(this->data[i]);
    vector<vector<T> >().swap(this->data);
  }

  //filling matrix with random values from I=]-1;1[
  void randomize() {
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
        this->data[i][j] = (T)randomDoubleZeroOne();
  }

  //clones a matrix and returns the copy
  static Matrix* clone(const Matrix& M) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<m->rows; ++i)
      for(int j=0; j<m->cols; ++j)
        m->data[i][j] = M.data[i][j];
    return m;
  }

  //transposes the matrix rows => columns i.e. [1][2] => [2][1]
  static Matrix* transpose(const Matrix& M) {
    Matrix *m = new Matrix(M.cols, M.rows);
    for(int i=0; i<m->rows; ++i)
      for(int j=0; j<m->cols; ++j)
        m->data[i][j] = M.data[j][i];
    return m;
  }

  //prints the data into the terminal
  void print() const {
    cout << "data =\n{" << endl;
    for(int i=0; i<this->rows; ++i) {
      cout << " [";
      for(int j=0; j<this->cols; ++j)
        cout << " " << this->data[i][j] << ",";
      cout << " ]," << endl;
    }
    cout << "}" << endl;
  }

  //adds a number to each element of the matrix directly
  void addNumber(const T& n) {
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
        this->data[i][j] += n;
  }
  void operator +=(const T& n) { addNumber(n); }

  //adds a number to each element of the matrix
  //returns the resulting matrix without changing the original
  static Matrix* addNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
        m->data[i][j] = M.data[i][j] + n;
    return m;
  }
  Matrix* operator +(const T& n) { return Matrix::addNumber(*this,n); }

  //subtracts a number to each element of the matrix directly
  void subtractNumber(const T& n) {
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
        this->data[i][j] -= n;
  }
  void operator -=(const T& n) { subtractNumber(n); }

  //subtracts a number to each element of the matrix
  //returns the resulting matrix without changing the original
  static Matrix* subtractNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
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
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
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
    for(int i=0; i<A.rows; ++i)
      for(int j=0; j<A.cols; ++j)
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
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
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
    for(int i=0; i<A.rows; ++i)
      for(int j=0; j<A.cols; ++j)
        m->data[i][j] = A.data[i][j] - B.data[i][j];
    return m;
  }
  Matrix* operator -(const Matrix& M) { return Matrix::subtractMatrix(*this,M); }

  //multiplies each element of the matrix with a number directly
  void scaleByNumber(const T& n) {
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
        data[i][j] *= n;
  }
  void operator *=(const T& n) { scaleByNumber(n); }

  //multiplies each element of the matrix with a number
  //returns the resulting matrix without changing the original
  static Matrix* scaleByNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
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
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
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
    for(int i=0; i<m->rows; ++i)
      for(int j=0; j<m->cols; ++j)
        m->data[i][j] = A.data[i][j] * B.data[i][j];
    return m;
  }
  Matrix* operator *(const Matrix& M) { return Matrix::scaleByMatrix(*this,M); }

  //divides each element of the matrix by a number directly
  void divideByNumber(const T& n) {
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
        this->data[i][j] /= n;
  }
  void operator /=(const T& n) { divideByNumber(n); }

  //divides each element of the matrix by a number
  //returns the resulting matrix without changing the original
  static Matrix* divideByNumber(const Matrix& M, const T& n) {
    Matrix *m = new Matrix(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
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
    for(int i=0; i<this->rows; ++i)
      for(int j=0; j<this->cols; ++j)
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
    for(int i=0; i<m->rows; ++i)
      for(int j=0; j<m->cols; ++j)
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
    for(int i=0; i<m->rows; ++i)
      for(int j=0; j<m->cols; ++j) {
        T sum = 0;
        for(int k=0; k<A.cols; ++k)
          sum += A.data[i][k] * B.data[k][j];
        m->data[i][j] = sum;
      }
    return m;
  }

  //converts a 1d vector to a matrix without changing the original
  static Matrix* fromVector(const vector<T>& vec) {
    Matrix *m = new Matrix(vec.size(), 1);
    for(int i=0; i<vec.size(); ++i)
      m->data[i][0] = vec[i];
    return m;
  }

  //converts a matrix to a 1d vector without changing the original
  static vector<T> toVector(const Matrix& M) {
    vector<T> vec;
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
        vec.push_back(M.data[i][j]);
    return vec;
  }
};


class NeuralNetwork {
  //stores number of nodes per layer => whole structure
  vector<int> numNodes;
  //number of layers (inputs are not counted)
  int layers;
  //factor for scaling the final outputs of feedForward
  double outputScalar;
  //store weights / biases of each layer
  vector<Matrix<double>*> weights, biases;
  //stores values/outputs of each layer
  mutable vector<Matrix<double>*> values;
  //learningRate:  rate of changes per tweak => pick a number out of I=]0;infinity[ (only <1 is useful)
  //               (the smaller the learning rate the finer the changes)
  //mutationRate:  chance of mutation for each value
  //mutationRange: range of mutation per value = maximum mutation (+ and -) possible for each value
  double learningRate, mutationRate, mutationRange;
  string activationFunction;

  //calculates number of hidden nodes for the first layer
  // based on the number of inputs and outputs
  int numHiddenNodes1stLayer(const int& nIn, const int& nOut) const {
    return sqrt(nIn*(nOut+2))+2*sqrt(nIn/(nOut+2));
  }

  //calculates number of hidden nodes for the second layer
  // based on the number of inputs and outputs
  int numHiddenNodes2ndLayer(const int& nIn, const int& nOut) const {
    return nOut*sqrt(nIn/(nOut+2));
  }

  //functions every neuron passes its input through
  double alpha(const double& x, const string& function) const {
    if(function == "sigmoid")    return 1/(1+exp(-x));
    if(function == "tanh")       return 2/(1+exp(-2*x))-1;
    if(function == "relu")       return ((x>0)?x:0);
    if(function == "leaky relu") return ((x>0)?x:(x/100));
    return 0;
  }

  //alpha's derivative
  double dAlpha(const double& y, const string& function) const {
    if(function == "sigmoid")    return y*(1-y);
    if(function == "tanh")       return 1-(pow(y,2));
    if(function == "relu")       return ((y>0)?1:0);
    if(function == "leaky relu") return ((y>0)?1:0.01);
    return 0;
  }

  public:
    //constructor based on a number of inputs and a number of outputs
    NeuralNetwork(const int& numInputs, const int& numOutputs):
    outputScalar(1.0), activationFunction("sigmoid"),
    learningRate(0.1), mutationRate(0.1), mutationRange(0.1) {
      int nNodes1stL = numHiddenNodes1stLayer(numInputs, numOutputs);
      int nNodes2ndL = numHiddenNodes2ndLayer(numInputs, numOutputs);
      numNodes.push_back(numInputs);
      if(nNodes1stL > 0) numNodes.push_back(nNodes1stL);
      if(nNodes2ndL > 0) numNodes.push_back(nNodes2ndL);
      numNodes.push_back(numOutputs);
      layers = numNodes.size()-1;
      //initialization of values and weights and biases with randomized values
      this->values.reserve(this->layers+1);
      this->weights.reserve(this->layers);
      this->biases.reserve(this->layers);
      this->values.push_back(new Matrix<double>(this->numNodes[0], 1));
      for(int i=0; i<this->layers; ++i) {
        this->values.push_back(new Matrix<double>(numNodes[i+1], 1));
        this->weights.push_back(new Matrix<double>(this->numNodes[i+1], this->numNodes[i]));
        this->biases.push_back(new Matrix<double>(this->numNodes[i+1], 1));
        this->weights[i]->randomize();
        this->biases[i]->randomize();
      }
    }

    //constructor creates based on a vector as structure template
    NeuralNetwork(const vector<int>& nodeVec):
    numNodes(nodeVec), layers(nodeVec.size()-1), outputScalar(1.0),
    activationFunction("sigmoid"),
    learningRate(0.1), mutationRate(0.1), mutationRange(0.1) {
      //initialization of values and weights and biases with randomized values
      this->values.reserve(this->layers+1);
      this->weights.reserve(this->layers);
      this->biases.reserve(this->layers);
      this->values.push_back(new Matrix<double>(this->numNodes[0], 1));
      for(int i=0; i<this->layers; ++i) {
        this->values.push_back(new Matrix<double>(numNodes[i+1], 1));
        this->weights.push_back(new Matrix<double>(this->numNodes[i+1], this->numNodes[i]));
        this->biases.push_back(new Matrix<double>(this->numNodes[i+1], 1));
        this->weights[i]->randomize();
        this->biases[i]->randomize();
      }
    }

    ~NeuralNetwork() {
      delete this->values[0];
      for(int i=0; i<this->layers; ++i) {
        delete this->values[i+1];
        delete this->weights[i];
        delete this->biases[i];
      }
      vector<Matrix<double>*>().swap(this->values);
      vector<Matrix<double>*>().swap(this->weights);
      vector<Matrix<double>*>().swap(this->biases);
    }

    static NeuralNetwork clone(const NeuralNetwork& otherNN) {
      NeuralNetwork NN(otherNN.numNodes);
      NN.layers = otherNN.layers;
      NN.activationFunction = otherNN.activationFunction;
      NN.learningRate  = otherNN.learningRate;
      NN.mutationRate  = otherNN.mutationRate;
      NN.mutationRange = otherNN.mutationRange;
      NN.values[0] = Matrix<double>::clone(*otherNN.values[0]);
      for(int i=0; i<NN.layers; ++i) {
        NN.values[i+1] = Matrix<double>::clone(*otherNN.values[i+1]);
        NN.weights[i]  = Matrix<double>::clone(*otherNN.weights[i]);
        NN.biases[i]   = Matrix<double>::clone(*otherNN.biases[i]);
      }
      return NN;
    }

    void setLearningRate (double n) { this->learningRate  = n; }
    double getLearningRate()  const { return this->learningRate;  }

    void setMutationRate (double n) { this->mutationRate  = n; }
    double getMutationRate()  const { return this->mutationRate;  }

    void setMutationRange(double n) { this->mutationRange = n; }
    double getMutationRange() const { return this->mutationRange; }

    void setOutputScalar (double n) { this->outputScalar  = n; }
    double getOutputScalar()  const { return this->outputScalar;  }

    void setAlpha(string s) {
      if(s == "sigmoid")    { this->activationFunction = s; return; }
      if(s == "tanh")       { this->activationFunction = s; return; }
      if(s == "relu")       { this->activationFunction = s; return; }
      if(s == "leaky relu") { this->activationFunction = s; return; }
      cout << s << " is not a valid activation function" << endl;
    }
    string getActivationFunction() const { return this->activationFunction; }




    //softmax function: f(x) = e^x/e^[sum] => [sum] = sum of all outputs
    //converts output layer to percentage chances
    //e.g.: [0; 0.5; 1; 1] => [0.0820...; 0.1353...; 0.2231...; 0.2231...]
    static vector<double> softmaxFunction(const vector<double>& V) {
      double sum = 0;
      vector<double> v;
      for(int i=0; i<V.size(); ++i)
        sum += V[i];
      for(int i=0; i<V.size(); ++i) {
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
      for(int i=0; i<V.size(); ++i)
        sum += V[i];
      for(int i=0; i<V.size(); ++i) {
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
    vector<double> feedForward(const vector<double>& inputVec) const {
      delete this->values[0];
      this->values[0] = Matrix<double>::fromVector(inputVec);
      //looping through each layer
      for(int i=1; i<this->layers+1; ++i) {
        //calculating layer's values with weighted sum + bias
        delete this->values[i];
        this->values[i] = Matrix<double>::matrixMultiply(*this->weights[i-1], *this->values[i-1]);
        *this->values[i] += *this->biases[i-1];
        //feeding each value through activation function
        for(int j=0; j<this->values[i]->rows; ++j)
          for(int k=0; k<this->values[i]->cols; ++k)
            this->values[i]->data[j][k] = alpha(this->values[i]->data[j][k], this->activationFunction);
      }
      //outputs of output layer = guess of the NeuralNetwork for the given inputs
      return Matrix<double>::toVector(*this->values[this->layers]);
    }

    vector<double> guess(const vector<double>& inputVec) const {
      vector<double> guessVec = this->feedForward(inputVec);
      for(int i=0; i<guessVec.size(); ++i)
        guessVec[i] *= this->outputScalar;
      return guessVec;
    }

    //tests the neural network for every given input and gives that as console output
    void test(const vector<vector<double> >& inputs, const vector<vector<double> >& targets) const {
      cout << endl << endl;
      for(int i=0; i<inputs.size(); ++i) {
        cout << "target[" << i << "] = [ ";
        for(int j=0; j<targets[i].size(); ++j)
          cout << targets[i][j] << ", ";
        cout << " ]" << endl;
        vector<double> guessVector = this->guess(inputs[i]);
        cout << "guess[" << i << "]  = [";
        for(int j=0; j<guessVector.size(); ++j)
          cout << guessVector[j] << ", ";
        cout << "]" << endl << endl;
      }
    }

    //trains the neural network by supervised learning
    void train(const vector<vector<double> >& inputs, const vector<vector<double> >& targets, const int& cycles) {
      cout << endl << endl;
      for(int i=0; i<cycles; ++i) {
        int rInt = (int)(randomDoubleZeroOne() * inputs.size());
        const vector<double>* inputP  = &inputs[rInt];
        const vector<double>* targetP = &targets[rInt];
        //feeding forward the inputs for later improvement
        feedForward(*inputP);
        Matrix<double>* targetMat = Matrix<double>::fromVector(*targetP);
        *targetMat /= this->outputScalar;
        //stores error per layer
        vector<Matrix<double>*> errors;
        errors.reserve(this->layers);
        //going through the NN layers backwards for optimizing weights and biases
        for(int j=this->layers; j>0; j--) {
          if(j==this->layers) {
            errors[j-1] = *targetMat - *this->values[j];
            delete targetMat;
          }
          else {
            //transposing the weights because of backpropagation
            Matrix<double>* weights_t = Matrix<double>::transpose(*this->weights[j]);
            errors[j-1] = Matrix<double>::matrixMultiply(*weights_t, *errors[j]);
            delete weights_t;
            delete errors[j];
          }
          Matrix<double>* gradient = Matrix<double>::clone(*this->values[j]);
          //feeding each element through the derivative of the activation function
          for(int k=0; k<gradient->rows; ++k)
            for(int l=0; l<gradient->cols; ++l)
              gradient->data[k][l] = dAlpha(gradient->data[k][l], this->activationFunction);
          //scaling gradient proportional to their error and by the learning rate
          Matrix<double>* scaledErrors = *errors[j-1] * this->learningRate;
          *gradient *= *scaledErrors;
          delete scaledErrors;
          //transposing the values because of backpropagation and calculating the changes
          Matrix<double>* values_t     = Matrix<double>::transpose(*this->values[j-1]);
          Matrix<double>* deltaWeights = Matrix<double>::matrixMultiply(*gradient, *values_t);
          delete values_t;
          //tweaking weights and biases
          *this->weights[j-1] += *deltaWeights;
          *this->biases[j-1]  += *gradient;
          delete deltaWeights;
          delete gradient;
        }
        delete errors[0];
        cout << "training cycle " << i+1 << " / " << cycles << " finished" << endl;
      }
      cout << "neural network trained with " << cycles
           << " cycles with learning rate of " << this->learningRate
           << ":" << endl;
    }

    //calculates total error of a neural network by adding up output errors for each input and target
    double errorCalc(const vector<vector<double> >& inputs, const vector<vector<double> >& targets) const {
      double totalError = 0;
      for(int i=0; i<inputs.size(); ++i) {
        vector<double> nnGuess = feedForward(inputs[i]);
        double outputError = 0;
        for(int j=0; j<targets[i].size(); ++j)
          outputError += abs(targets[i][j] - nnGuess[j]);
        totalError += outputError;
        nnGuess.clear();
      }
      return totalError;
    }

    //finds the two best neural networks for a population by comparing the total errors
    static vector<NeuralNetwork*> findParents(const vector<NeuralNetwork*>& population,
                                              const vector<vector<double> >& inputs,
                                              const vector<vector<double> >& targets) {
      //initializing dad and mom as first neural networks of population
      NeuralNetwork* dad = population[0];
      NeuralNetwork* mom = population[1];
      double errorDad, errorMom, errorCurrent;
      //making sure dad is the better then mom
      errorDad = dad->errorCalc(inputs, targets);
      errorMom = mom->errorCalc(inputs, targets);
      if(errorMom < errorDad) {
        NeuralNetwork* swap = dad;
        dad = mom;
        mom = swap;
      }
      //looping through whole population
      for(int i=2; i<population.size(); ++i) {
        //calculating errror of mom, dad, and current neural network for comparison
        errorDad = dad->errorCalc(inputs, targets);
        errorMom = mom->errorCalc(inputs, targets);
        errorCurrent = population[i]->errorCalc(inputs, targets);
        //if current neural network is worse then mom (2nd place) or as good as mom (2nd place) so also as dad (1st place)
        //  nothing happens
        if(errorCurrent >= errorMom) {
          delete population[i];
          continue;
        }
        //if current neural network is better then mom (2nd place) and worse then dad (1st place) or as good as dad (1st place)
        //  current neural network becomes mom and dad stays the same
        if((errorCurrent < errorMom) && (errorCurrent >= errorDad)) {
          delete mom;
          mom = population[i];
          continue;
        }
        //if current neural network is better then dad (1st place) so also better then mom (2nd place)
        //  dad becomes mom and current neural network becomes dad
        if(errorCurrent < errorDad) {
          delete mom;
          mom = dad;
          dad = population[i];
        }
      }
      vector<NeuralNetwork*> parents;
      parents.reserve(2);
      parents.push_back(dad);
      parents.push_back(mom);
      return parents;
    }

    //creates a new neural network with weights and biases equal to the mean values of the two "parents"
    static NeuralNetwork* crossover(const NeuralNetwork& A, const NeuralNetwork& B) {
      NeuralNetwork *AB = new NeuralNetwork(A.numNodes);
      AB->activationFunction = A.activationFunction;
      //looping over every single weight
      for(int i=0; i<AB->weights.size(); ++i)
        for(int j=0; j<AB->weights[i]->rows; ++j)
          for(int k=0; k<AB->weights[i]->cols; ++k)
            //AB's weight equals mean of A's and B's weight
            AB->weights[i]->data[j][k] = (A.weights[i]->data[j][k]+B.weights[i]->data[j][k])/2;
      //looping over every single bias
      for(int i=0; i<AB->biases.size(); ++i)
        for(int j=0; j<AB->biases[i]->rows; ++j)
          for(int k=0; k<AB->biases[i]->cols; ++k)
            //AB's weight equals mean of A's and B's bias
            AB->biases[i]->data[j][k] = (A.biases[i]->data[j][k]+B.biases[i]->data[j][k])/2;
      return AB;
    }

    //mutates a neural network's weights and biases by adding or subtracting a random value
    void mutate() {
      //looping over every single weight
      for(int i=0; i<this->weights.size(); ++i)
        for(int j=0; j<this->weights[i]->rows; ++j)
          for(int k=0; k<this->weights[i]->cols; ++k) {
            //making sure the percentage mutation rate is kept
            double chance = randomDoubleZeroOne();
            if(chance < this->mutationRate)
              //mutating weight by random value from I=]-mutation range; mutation range[
              this->weights[i]->data[j][k] += this->mutationRange * randomDoublePlusMinusOne();
          }
      //looping over every single bias
      for(int i=0; i<this->biases.size(); ++i)
        for(int j=0; j<this->biases[i]->rows; ++j)
          for(int k=0; k<this->biases[i]->cols; ++k) {
            //making sure the percentage mutation rate is kept
            double chance = randomDoubleZeroOne();
            if(chance < this->mutationRate)
              //mutating bias by random value from I=]-mutation range; mutation range[
              this->biases[i]->data[j][k] += this->mutationRange * randomDoublePlusMinusOne();
          }
    }

    //evolves a new population based on the two best neural networks of an existing population without chaning it
    static void evolveOneNextGeneration(vector<NeuralNetwork*>& population,
                                     const vector<vector<double> >& inputs,
                                     const vector<vector<double> >& targets,
                                     const double& mutateRate,
                                     const double& mutateRange) {
      vector<NeuralNetwork*> dadAndMom = NeuralNetwork::findParents(population, inputs, targets);
      for(int i=0; i<population.size(); ++i) {
        population[i] = NeuralNetwork::crossover(*dadAndMom[0], *dadAndMom[1]);
        population[i]->mutationRate  = mutateRate;
        population[i]->mutationRange = mutateRange;
        population[i]->mutate();
      }
      delete dadAndMom[0];
      delete dadAndMom[1];
      dadAndMom.clear();
    }

   //evolves a n (function parameter) population based on the two best neural networks of an existing population without chaning it
   static void evolveNNextGenerations(vector<NeuralNetwork*>& population,
                                    const vector<vector<double> >& inputs,
                                    const vector<vector<double> >& targets,
                                    const double& mutateRate,
                                    const double& mutateRange,
                                    const int& generations) {
      for(int i=1; i<=generations; ++i) {
        NeuralNetwork::evolveOneNextGeneration(population, inputs, targets, mutateRate, mutateRange);
        cout << "generation " << i << " / " << generations << " evolved" << endl;
      }
   }
};
