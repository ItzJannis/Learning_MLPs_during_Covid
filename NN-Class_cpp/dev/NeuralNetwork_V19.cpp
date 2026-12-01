#include <iostream>
#include <vector>
#include <random>
#include <cstdlib>
#include <cmath>
using namespace std;



default_random_engine generator;
uniform_real_distribution<double> distributionDoubleZeroOne(0.0001,0.9999);
uniform_real_distribution<double> distributionDoublePlusMinusOne(-0.9999,0.9999);
uniform_int_distribution<double> distributionInt(0,3);


double randomDoubleZeroOne() {
  return distributionDoubleZeroOne(generator);
}

double randomDoublePlusMinusOne() {
  return distributionDoublePlusMinusOne(generator);
}

double randomInt() {
  return distributionInt(generator);
}



//outsourcing to seperate file later
struct Matrix {
  int rows, cols;
  vector< vector<double> > data;

  Matrix(): rows(1), cols(1) {
    for(int i=0; i<rows; ++i) {
      vector<double> initVec;
      data.push_back(initVec);
      for(int j=0; j<cols; ++j)
        data[i].push_back(0);
    }
  }

  Matrix(int r, int c): rows(r), cols(c) {
    for(int i=0; i<rows; ++i) {
      vector<double> initVec;
      data.push_back(initVec);
      for(int j=0; j<cols; ++j)
        data[i].push_back(0);
    }
  }

  void randomize() {
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] = randomDoubleZeroOne();
  }

  static Matrix clone(const Matrix& M) {
    Matrix m(M.rows, M.cols);
    for(int i=0; i<m.rows; ++i)
      for(int j=0; j<m.cols; ++j)
        m.data[i][j] = M.data[i][j];
    return m;
  }

  static Matrix transpose(const Matrix& M) {
    Matrix m(M.cols, M.rows);
    for(int i=0; i<m.rows; ++i)
      for(int j=0; j<m.cols; ++j)
        m.data[i][j] = M.data[j][i];
    return m;
  }

  void print() const {
    cout << "data =\n{" << endl;
    for(int i=0; i<rows; ++i) {
      cout << " [";
      for(int j=0; j<cols; ++j)
        cout << " " << data[i][j] << ",";
      cout << " ]," << endl;
    }
    cout << "}" << endl;
  }

  void addNumber(const double& n) {
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] += n;
  }

  void operator += (const double& n) {
    addNumber(n);
  }

  static Matrix addNumber(const Matrix& M, const double& n) {
    Matrix m(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
        m.data[i][j] = M.data[i][j] + n;
    return m;
  }

  Matrix operator + (const double& n) {
    return Matrix::addNumber(*this,n);
  }

  void subtractNumber(const double& n) {
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] -= n;
  }

  void operator -= (const double& n) {
    subtractNumber(n);
  }

  static Matrix subtractNumber(const Matrix& M, const double& n) {
    Matrix m(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
        m.data[i][j] = M.data[i][j] - n;
    return m;
  }

  Matrix operator - (const double& n) {
    return Matrix::subtractNumber(*this,n);
  }

  void addMatrix(const Matrix& M) {
    if (rows != M.rows || cols != M.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return;
    }
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] += M.data[i][j];
  }

  void operator += (const Matrix& M) {
    addMatrix(M);
  }

  static Matrix addMatrix(const Matrix& A, const Matrix& B) {
    Matrix m(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return m;
    }
    for(int i=0; i<A.rows; ++i)
      for(int j=0; j<A.cols; ++j)
        m.data[i][j] = A.data[i][j] + B.data[i][j];
    return m;
  }

  Matrix operator + (const Matrix& M) {
    return Matrix::addMatrix(*this,M);
  }

  void subtractMatrix(const Matrix& M) {
    if (rows != M.rows || cols != M.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return;
    }
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] -= M.data[i][j];
  }

  void operator -= (const Matrix& M) {
    subtractMatrix(M);
  }

  static Matrix subtractMatrix(const Matrix& A, const Matrix& B) {
    Matrix m(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match columns and rows of B." << endl;
      return m;
    }
    for(int i=0; i<A.rows; ++i)
      for(int j=0; j<A.cols; ++j)
        m.data[i][j] = A.data[i][j] - B.data[i][j];
    return m;
  }

  Matrix operator - (const Matrix& M) {
    return Matrix::subtractMatrix(*this,M);
  }

  void scaleByNumber(const double& n) {
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] *= n;
  }

  void operator *= (const double& n) {
    scaleByNumber(n);
  }

  static Matrix scaleByNumber(const Matrix& M, const double& n) {
    Matrix m(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
        m.data[i][j] = M.data[i][j] * n;
    return m;
  }

  Matrix operator * (const double& n) {
    return Matrix::scaleByNumber(*this,n);
  }

  void scaleByMatrix(const Matrix& M) {
    if (rows != M.rows || cols != M.cols) {
      cout << "columns and rows of this must match colums and rows of M." << endl;
      return;
    }
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] *= M.data[i][j];
  }

  void operator *= (const Matrix& M) {
    scaleByMatrix(M);
  }

  static Matrix scaleByMatrix(const Matrix& A, const Matrix& B) {
    Matrix m(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match colums and rows of B." << endl;
      return m; }
    for(int i=0; i<m.rows; ++i)
      for(int j=0; j<m.cols; ++j)
        m.data[i][j] = A.data[i][j] * B.data[i][j];
    return m;
  }

  Matrix operator * (const Matrix& M) {
    return Matrix::scaleByMatrix(*this,M);
  }

  void divideByNumber(const double& n) {
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] /= n;
  }

  void operator /= (const double& n) {
    divideByNumber(n);
  }

  static Matrix divideByNumber(const Matrix& M, const double& n) {
    Matrix m(M.rows, M.cols);
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
        m.data[i][j] = M.data[i][j] / n;
    return m;
  }

  Matrix operator / (const double& n) {
    return Matrix::divideByNumber(*this,n);
  }

  void divideByMatrix(const Matrix& M) {
    if (rows != M.rows || cols != M.cols) {
      cout << "columns and rows of this must match colums and rows of M." << endl;
      return;
    }
    for(int i=0; i<rows; ++i)
      for(int j=0; j<cols; ++j)
        data[i][j] /= M.data[i][j];
  }

  void operator /= (const Matrix& M) {
    divideByMatrix(M);
  }

  static Matrix divideByMatrix(const Matrix& A, const Matrix& B) {
    Matrix m(A.rows, A.cols);
    if (A.rows != B.rows || A.cols != B.cols) {
      cout << "columns and rows of A must match colums and rows of B." << endl;
      return m; }
    for(int i=0; i<m.rows; ++i)
      for(int j=0; j<m.cols; ++j)
        m.data[i][j] = A.data[i][j] / B.data[i][j];
    return m;
  }

  Matrix operator / (const Matrix& M) {
    return Matrix::divideByMatrix(*this,M);
  }

  static Matrix matMultiply(const Matrix& A, const Matrix& B) {
    Matrix m(A.rows, B.cols);
    if (A.cols != B.rows) {
      cout << "columns of A must match rows of B." << endl;
      return m;
    }
    for(int i=0; i<m.rows; ++i)
      for(int j=0; j<m.cols; ++j) {
        double sum = 0;
        for(int k=0; k<A.cols; ++k)
          sum += A.data[i][k] * B.data[k][j];
        m.data[i][j] = sum;
      }
    return m;
  }

  static Matrix fromVector(const vector<double>& vec) {
    Matrix m(vec.size(), 1);
    for(int i=0; i<vec.size(); ++i)
      m.data[i][0] = vec[i];
    return m;
  }

  static vector<double> toVector(const Matrix& M) {
    vector<double> vec;
    for(int i=0; i<M.rows; ++i)
      for(int j=0; j<M.cols; ++j)
        vec.push_back(M.data[i][j]);
    return vec;
  }
};



//outsourcing to seperate file later
class NeuralNetwork {
  vector<int> numNodes;   //stores number of nodes per layer
  int layers;           //number of layers (inputs are not counted)
  mutable vector<Matrix> values, weights, biases;  //stores values/outputs , weights and biases of each layer

  //activation functions
  double alpha(const double& x, const string& function) const {
    if(function == "sigmoid") return 1/(1+exp(-x));
    if(function == "tanh")    return 2/(1+exp(-2*x))-1;
    cout << function << " is not a valid activation function" << endl;
    return 0;
  }

  //activation functions' derivative
  double dAlpha(const double& y, const string& function) const {
    if(function == "sigmoid") return y*(1-y);
    if(function == "tanh")    return 1-(pow(y,2));
    cout << function << " is not a valid activation function" << endl;
    return 0;
  }

  public:
    double learningRate;  //rate of changes per tweak => pick a number out of I=]0;infinity[ (only <1 is useful)
                          //(the smaller the learning rate the finer the changes)
    double mutationRate;  //chance of mutation for each value
    double mutationRange; //range of mutations
    string activationFunction;    //stores which activation function is used

    NeuralNetwork(const vector<int>& nodeVec): numNodes(nodeVec) {
      layers = numNodes.size()-1;
      activationFunction = "sigmoid";
      learningRate = 0.1;
      mutationRate = 0.1;
      mutationRange = 0.1;
      for(int i=0; i<layers; ++i) {  //initialization of all weights and biases
        weights.push_back(Matrix(numNodes[i+1], numNodes[i]));
        weights[i].randomize();
        biases.push_back(Matrix(numNodes[i+1], 1));
        biases[i].randomize();
      }
    }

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

    static vector<double> convertOutputsToChances(const vector<double>& outputs) {
      vector<double> chances;
      chances = NeuralNetwork::softmaxFunction(outputs);
      return chances;
    }

    vector<double> feedForward(const vector<double>& inputVec) const {
      values.clear();
      values.push_back(Matrix::fromVector(inputVec));
      for(int i=1; i<layers+1; ++i) {                                     //looping through each layer
        values.push_back(Matrix::matMultiply(weights[i-1], values[i-1])); //weighted sum for layer
        values[i] += biases[i-1];                                         //adding biases to sum
        for(int j=0; j<values[i].rows; ++j)
          for(int k=0; k<values[i].cols; ++k)
            values[i].data[j][k] = alpha(values[i].data[j][k], activationFunction); //feeding each value through ativation function
      }
      return Matrix::toVector(values[layers]);  //outputs of output layer = guess of the NeuralNetwork for the given inputs
    }

    void train(const vector<double>& inputVec, const vector<double>& targetVec) const {
      feedForward(inputVec);
      Matrix targetMat = Matrix::fromVector(targetVec);
      vector<Matrix> errors; //stores error per layer
      for(int i=0; i<layers; ++i)
        errors.push_back(Matrix());
      for(int i=layers; i>0; --i) { //going through the NN layers backwards for optimizing weights and biases
        Matrix weights_t = Matrix::transpose(weights[i]);
/*omega*/errors[i-1] = (i == layers ? (targetMat - values[i]) : Matrix::matMultiply(weights_t, errors[i]));
        Matrix gradient = values[i];
        for(int j=0; j<gradient.rows; ++j)
          for(int k=0; k<gradient.cols; ++k)
            gradient.data[j][k] = dAlpha(gradient.data[j][k], activationFunction);  //feeding each element in dirivative of activation function
        gradient *= errors[i-1] * learningRate;                     //scaling gradient proportional to their error and by the learning rate
        Matrix values_t =  Matrix::transpose(values[i-1]);          //transposing the values for backpropagation
        Matrix deltaWeights = Matrix::matMultiply(gradient, values_t); //calculating tweaking differences
        weights[i-1] += deltaWeights; //tweaking weights
        biases[i-1]  += gradient;     //tweaking biases
      }
    }

    double totalErrorCalc(const vector< vector<double> >& inputs, const vector< vector<double> >& targets) {
      double totalError = 0;
      for(int i=0; i<inputs.size(); ++i) {
        vector<double> nnGuess = feedForward(inputs[i]);
        double outputError = 0;
        for(int j=0; j<targets[i].size(); ++j)
          outputError += abs(targets[i][j] - nnGuess[j]);
        totalError += outputError;
      }
      return totalError;
    }

    static vector<NeuralNetwork> findParents(const vector<NeuralNetwork*>& population, const vector< vector<double> >& inputs, const vector< vector<double> >& targets) {
      NeuralNetwork dad = *population[0];
      NeuralNetwork mom = *population[1];
      double errorDad = dad.totalErrorCalc(inputs, targets);
      double errorMom = mom.totalErrorCalc(inputs, targets);
      if(errorMom < errorDad) {
        NeuralNetwork swap = dad;
        dad = mom;
        mom = swap;
      }
      for(int i=2; i<population.size(); ++i) {
        double errorDad = dad.totalErrorCalc(inputs, targets);
        double errorMom = mom.totalErrorCalc(inputs, targets);
        double errorCurrent = population[i]->totalErrorCalc(inputs, targets);
        if(errorCurrent < errorDad) {
          mom = dad;
          dad = *population[i];
        }
        else if(errorCurrent < errorMom) mom = *population[i];
      }
      vector<NeuralNetwork> parents;
      parents.push_back(dad);
      parents.push_back(mom);
      return parents;
    }

    static NeuralNetwork crossover(const NeuralNetwork& A, const NeuralNetwork& B) {
      NeuralNetwork AB(A.numNodes);
      AB.activationFunction = A.activationFunction;
      for(int i=0; i<AB.weights.size(); ++i)
        for(int j=0; j<AB.weights[i].rows; ++j)
          for (int k=0; k<AB.weights[i].cols; ++k)
            AB.weights[i].data[j][k] = (A.weights[i].data[j][k] + B.weights[i].data[j][k])/2;
      for(int i=0; i<AB.biases.size(); ++i)
        for(int j=0; j<AB.biases[i].rows; ++j)
          for (int k=0; k<AB.biases[i].cols; ++k)
            AB.biases[i].data[j][k] = (A.biases[i].data[j][k] + B.biases[i].data[j][k])/2;
      return AB;
    }

    void mutate() {
      for(int i=0; i<weights.size(); ++i)
        for(int j=0; j<weights[i].rows; ++j)
          for (int k=0; k<weights[i].cols; ++k) {
            double rD = randomDoublePlusMinusOne();
            if(rD < mutationRate)
              weights[i].data[j][k] += mutationRange*randomDoublePlusMinusOne();
          }
      for(int i=0; i<biases.size(); ++i)
        for(int j=0; j<biases[i].rows; ++j)
          for (int k=0; k<biases[i].cols; ++k) {
            double rD = randomDoublePlusMinusOne();
            if(rD < mutationRate)
              biases[i].data[j][k] += mutationRange*randomDoublePlusMinusOne();
          }
    }

    static vector<NeuralNetwork*> evolveNextGeneration(vector<NeuralNetwork*>& population, const vector<NeuralNetwork>& parents, const double mutateRate, const double mutateRange) {
      vector<NeuralNetwork*> nextGeneration;
      for(int i=0; i<population.size(); ++i) {
        nextGeneration.push_back(population[i]);
        *nextGeneration[i] = NeuralNetwork::crossover(parents[0], parents[1]);
        nextGeneration[i]->mutationRate = mutateRate;
        nextGeneration[i]->mutationRange = mutateRange;
        nextGeneration[i]->mutate();
      }
      return nextGeneration;
    }
};



vector<int> nnSetup;
vector< vector<double> > nnInput, nnTarget;
vector<NeuralNetwork*> currentPopulation;
vector<NeuralNetwork> currentParents;
int trainSessions, trainCycles, populationSize, generations, debugOutputs;
double lRate, mRate, mRange;
bool continueTraining = true;
bool continueEvolution = true;


void xorProblem() {
  nnSetup.clear();
  nnSetup.push_back(2);
  nnSetup.push_back(4);
  nnSetup.push_back(2);
  nnSetup.push_back(1);
  cout << "initialized xor problem" << endl;
  for(int i=0; i<4; ++i) {
    vector<double> tempVec;
    nnInput.push_back(tempVec);
    nnTarget.push_back(tempVec);
  }
  nnInput[0].push_back(0.0); nnInput[0].push_back(0.0);     nnTarget[0].push_back(0.0);
  nnInput[1].push_back(0.0); nnInput[1].push_back(1.0);     nnTarget[1].push_back(1.0);
  nnInput[2].push_back(1.0); nnInput[2].push_back(0.0);     nnTarget[2].push_back(1.0);
  nnInput[3].push_back(1.0); nnInput[3].push_back(1.0);     nnTarget[3].push_back(0.0);
}


void testProblem() {
  nnSetup.clear();
  nnSetup.push_back(3);
  nnSetup.push_back(12);
  nnSetup.push_back(12);
  nnSetup.push_back(8);
  nnSetup.push_back(1);
  cout << "initialized test problem" << endl;
  for(int i=0; i<11; ++i) {
    vector<double> tempVec;
    nnInput.push_back(tempVec);
    nnTarget.push_back(tempVec);
  }
  nnInput[0].push_back(0.0); nnInput[0].push_back(0.0); nnInput[0].push_back(0.0);
  nnTarget[0].push_back(0.0);

  nnInput[1].push_back(0.0); nnInput[1].push_back(0.0); nnInput[1].push_back(1.0);
  nnTarget[1].push_back(0.333333);
  nnInput[2].push_back(0.0); nnInput[2].push_back(1.0); nnInput[2].push_back(0.0);
  nnTarget[2].push_back(0.333333);
  nnInput[3].push_back(1.0); nnInput[3].push_back(0.0); nnInput[3].push_back(0.0);
  nnTarget[3].push_back(0.333333);

  nnInput[4].push_back(0.0); nnInput[4].push_back(1.0); nnInput[4].push_back(1.0);
  nnTarget[4].push_back(0.666666);
  nnInput[5].push_back(1.0); nnInput[5].push_back(0.0); nnInput[5].push_back(1.0);
  nnTarget[5].push_back(0.666666);

  nnInput[6].push_back(0.0); nnInput[6].push_back(1.0); nnInput[6].push_back(1.0);
  nnTarget[6].push_back(0.666666);
  nnInput[7].push_back(1.0); nnInput[7].push_back(1.0); nnInput[7].push_back(0.0);
  nnTarget[7].push_back(0.666666);

  nnInput[8].push_back(1.0); nnInput[8].push_back(0.0); nnInput[8].push_back(1.0);
  nnTarget[8].push_back(0.666666);
  nnInput[9].push_back(1.0); nnInput[9].push_back(1.0); nnInput[9].push_back(0.0);
  nnTarget[9].push_back(0.666666);

  nnInput[10].push_back(1.0); nnInput[10].push_back(1.0); nnInput[10].push_back(1.0);
  nnTarget[10].push_back(1.0);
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
  cout << "How often do you want the nn to be trained per Session?" << endl;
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
  cout << "How many 'debug outputs' do you want to be printed out? (min. 1)" << endl;
  cin >> debugOutputs;
}


void checkContinueEvolution() {
  cout << "Do you want to evolve the population again? (y/n)" << endl;
  char answer;
  cin >> answer;
  continueEvolution = false;
  if(answer == 'y') continueEvolution = true;
}


void guessNN(const NeuralNetwork& NN, const vector<double>& input) {
  vector<double> nnGuess = NN.feedForward(input);
  cout << "nnGuess = [";
  for(int i=0; i<nnGuess.size(); ++i)
    cout << nnGuess[i] << ", ";
  cout << "]\n";
}


void trainNN(const NeuralNetwork& NN) {
  cout << "wait for training..." << endl;
  for(int i=0; i<trainSessions; ++i)
    for(int j=0; j<trainCycles; ++j) {
      int rInt = randomInt();
      NN.train(nnInput[rInt], nnTarget[rInt]);
    }
  cout << "nn trained in " << trainSessions
       << " sessions by " << trainCycles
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
    for(int i=0; i<nnInput.size(); ++i)
      guessNN(nn, nnInput[i]);
    trainNN(nn);
    for(int i=0; i<nnInput.size(); ++i)
      guessNN(nn, nnInput[i]);
    checkContinueTraining();
  }
}


void evolveChosen() {
  initPopulation();
  for(int i=0; i<populationSize; ++i)
    currentPopulation.push_back(new NeuralNetwork(nnSetup));
  cout << "population created" << endl;
  while(continueEvolution) {
    initEvolution();
    for(int i=0; i<generations; ++i) {
      currentParents = NeuralNetwork::findParents(currentPopulation, nnInput, nnTarget);
      currentPopulation = NeuralNetwork::evolveNextGeneration(currentPopulation, currentParents, mRate, mRange);
      if(debugOutputs!=0)
        if(i%(generations / debugOutputs) == 0)
          for(int i=0; i<nnInput.size(); ++i)
            guessNN(currentParents[0], nnInput[i]);
    cout << "generation " << i+1 << " evolved"<<endl;
    }
    for(int i=0; i<nnInput.size(); ++i)
      guessNN(currentParents[0], nnInput[i]);
    checkContinueEvolution();
  }
}


int main() {
  cout << "\n\n";

  initSetupData();
  char trainOrEvolve;
  cout << "Do you want to train (t) a neural network or to evolve (e) one?" << endl;
  cin >> trainOrEvolve;

  if(trainOrEvolve == 't') trainChosen();
  if(trainOrEvolve == 'e') evolveChosen();

  cout << "\n\n";
  return 0;
}
