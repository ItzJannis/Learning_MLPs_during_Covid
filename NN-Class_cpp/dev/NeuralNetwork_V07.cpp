#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <random>
using namespace std;

default_random_engine generator;
uniform_real_distribution<double> distributionDouble(0.0001,0.9999);
uniform_int_distribution<double> distributionInt(0,4);

double randomDouble(){ return distributionDouble(generator); }
double randomInt(){ return distributionInt(generator); }

//outsourcing to seperate file later
class Matrix
{
  public:
    int rows, cols;
    vector< vector<double> > data;

    Matrix(int r, int c)
    {
      rows = r; cols = c;
      for(int i=0; i<rows; i++)
      {
        vector<double> tempVec;
        data.push_back(tempVec);
        for(int j=0; j<cols; j++)
          data[i].push_back(0);
      }
    }

    void randomize()
    {
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] = randomDouble();
    }

    static Matrix clone(Matrix M)
    {
      Matrix m(M.rows, M.cols);
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          m.data[i][j] = M.data[i][j];
      return m;
    }

    static Matrix transpose(Matrix M)
    {
      Matrix m(M.cols, M.rows);
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          m.data[i][j] = M.data[j][i];
      return m;
    }

    void print()
    {
      cout << "data =\n{" << endl;
      for(int i=0; i<rows; i++)
      {
        cout << " [";
        for(int j=0; j<cols; j++)
          cout << " " << data[i][j] << ",";
        cout << " ]," << endl;
      }
      cout << "}" << endl;
    }

    void addNumber(double n)
    {
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] += n;
    }

    static Matrix addNumber(Matrix M, double n)
    {
      Matrix m(M.rows, M.cols);
      for(int i=0; i<M.rows; i++)
        for(int j=0; j<M.cols; j++)
          m.data[i][j] = M.data[i][j] + n;
      return m;
    }

    void subtractNumber(double n)
    {
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] -= n;
    }

    static Matrix subtractNumber(Matrix M, double n)
    {
      Matrix m(M.rows, M.cols);
      for(int i=0; i<M.rows; i++)
        for(int j=0; j<M.cols; j++)
          m.data[i][j] = M.data[i][j] - n;
      return m;
    }

    void addMatrix(Matrix M)
    {
      if (rows != M.rows || cols != M.cols)
      {
        cout << "columns and rows of A must match columns and rows of B." << endl;
        return;
      }
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] += M.data[i][j];
    }

    static Matrix addMatrix(Matrix A, Matrix B)
    {
      Matrix m(A.rows, A.cols);
      if (A.rows != B.rows || A.cols != B.cols)
      {
        cout << "columns and rows of A must match columns and rows of B." << endl;
        return m;
      }
      for(int i=0; i<A.rows; i++)
        for(int j=0; j<A.cols; j++)
          m.data[i][j] = A.data[i][j] + B.data[i][j];
      return m;
    }

    void subtractMatrix(Matrix M)
    {
      if (rows != M.rows || cols != M.cols)
      {
        cout << "columns and rows of A must match columns and rows of B." << endl;
        return;
      }
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] -= M.data[i][j];
    }

    static Matrix subtractMatrix(Matrix A, Matrix B)
    {
      Matrix m(A.rows, A.cols);
      if (A.rows != B.rows || A.cols != B.cols)
      {
        cout << "columns and rows of A must match columns and rows of B." << endl;
        return m;
      }
      for(int i=0; i<A.rows; i++)
        for(int j=0; j<A.cols; j++)
          m.data[i][j] = A.data[i][j] - B.data[i][j];
      return m;
    }

    void scaleByNumber(double n)
    {
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] *= n;
    }

    static Matrix scaleByNumber(Matrix M, double n)
    {
      Matrix m(M.rows, M.cols);
        for(int i=0; i<M.rows; i++)
          for(int j=0; j<M.cols; j++)
            m.data[i][j] = M.data[i][j] * n;
      return m;
    }

    static Matrix scaleByMatrix(Matrix A, Matrix B)
    {
      Matrix m(A.rows, A.cols);
      if (A.rows != B.rows || A.cols != B.cols)
      {
          cout << "columns and rows of A must match colums and rows of B." << endl;
          return m;
      }
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          m.data[i][j] = A.data[i][j] * B.data[i][j];
      return m;
    }

    static Matrix multiply(Matrix A, Matrix B)
    {
      Matrix m(A.rows, B.cols);
      if (A.cols != B.rows)
      {
        cout << "columns of A must match rows of B." << endl;
        return m;
      }
      for(int i=0; i<m.rows; i++)
        for(int j=0; j<m.cols; j++)
          {
            double sum = 0;
            for(int k=0; k<A.cols; k++)
              sum += A.data[i][k] * B.data[k][j];
            m.data[i][j] = sum;
          }
      return m;
    }

    static Matrix fromVector(vector<double> vec)
    {
      Matrix m(vec.size(), 1);
        for(int i=0; i<vec.size(); i++)
          m.data[i][0] = vec[i];
      return m;
    }

    static vector<double> toVector(Matrix M)
    {
      vector<double> vec;
      for(int i=0; i<M.rows; i++)
        for(int j=0; j<M.cols; j++)
          vec.push_back(M.data[i][j]);
      return vec;
    }
};

//outsourcing to seperate file later
class NeuralNetwork
{
  public:
    vector<int> nNodes;     //stores number of nodes per layer
    int layers;             //number of layers (inputs are not counted)
    double learningRate;    //rate of changes per tweak => pick a number out of I=]0;infinity[ (only <1 is useful)
                            //(the smaller the learning rate the finer the changes)
    vector<Matrix> values;  //stores values/outputs of each layer
    vector<Matrix> weights; //stores weights of each layer
    vector<Matrix> biases;  //stores bias of each layer

    NeuralNetwork(vector<int> nodeVec)
    {
      nNodes = nodeVec;
      layers = nNodes.size()-1;

      //initialization of all weights
      weights.clear();
      for(int i=0; i<layers; i++)
      {
        weights.push_back(Matrix(nNodes[i+1], nNodes[i]));
        weights[i].randomize();
      }

      //initialization of all biases
      biases.clear();
      for(int i=0; i<layers; i++)
      {
        biases.push_back(Matrix(nNodes[i+1], 1));
        biases[i].randomize();
      }
    }

    //activation function //SigmoidFunction: f(x) = 1 / ( 1 + e^(-x) )
    double alpha(double x){ return (1 / (1 + exp(-x))); }

    //dirivative of activation function
    double dAlpha(double y){ return (y * (1 - y)); }

    vector<double> feedForward(vector<double> inputVec)
    {
      values.clear();
      values.push_back(Matrix::fromVector(inputVec));

      for(int i=1; i<layers+1; i++) //looping through each layer
      {
        values.push_back(Matrix::multiply(weights[i-1], values[i-1]));  //weighted sum for layer
        values[i].addMatrix(biases[i-1]);                               //adding biases to sum
        for(int j=0; j<values[i].rows; j++)
          for(int k=0; k<values[i].cols; k++)
            values[i].data[j][k] = alpha(values[i].data[j][k]); //feeding each element through ativation function
      }

      vector<double> guess = Matrix::toVector(values[layers]);  //outputs of output layer = guess of the NeuralNetwork for the given inputs
      return guess;
    }

    void train(vector<double> inputVec, vector<double> targetVec)
    {
      feedForward(inputVec);

      Matrix target = Matrix::fromVector(targetVec); //converting targets in vector to matrix

      vector<Matrix> errors;    //stores error per layer
      vector<Matrix> weights_t; //stores transposed weights (needed because of going backwards through NN for tweaking)
      vector<Matrix> values_t;  //stores transposed values (needed because of going backwards through NN for tweaking)

      for(int i=0; i<layers; i++) //needs improvement
      {                            //-> should be changed so that the walkthrough from the back to the front works without this "filling"
        errors.push_back(Matrix(1,1));
        weights_t.push_back(Matrix(1,1));
        values_t.push_back(Matrix(1,1));
      }
      values_t.push_back(Matrix(1,1));


      for(int i=layers; i>0; i--) //going through the NN layers backwards for optimizing weights and biases
      {
        if(i==layers) errors[i-1] = Matrix::subtractMatrix(target, values[i]); //output's errors = target - outputs' outputs
        else
        {
          weights_t[i] = Matrix::transpose(weights[i]);             //because of going backwards through NN matrices have to be transposed for calculation
          errors[i-1] = Matrix::multiply(weights_t[i], errors[i]);; //errors of hidden layers are proportional to their weight(=impact on final guess)
        }

        Matrix gradient = values[i];

        for(int j=0; j<gradient.rows; j++)
          for(int k=0; k<gradient.cols; k++)
            gradient.data[j][k] = dAlpha(gradient.data[j][k]);    //feeding each element through dirivative of activation function

        gradient = Matrix::scaleByMatrix(gradient, errors[i-1]);  //scaling gradient by their error for changes beeing proportional to it
        gradient.scaleByNumber(learningRate);                     //scaling gardient also by learning rate

        values_t[i-1] = Matrix::transpose(values[i-1]);                  //because of going backwards through NN matrices have to be transposed for calculation
        Matrix deltaWeights = Matrix::multiply(gradient, values_t[i-1]); //calculating tweaking differences

        weights[i-1].addMatrix(deltaWeights); //tweaking weights
        biases[i-1].addMatrix(gradient);      //tweaking biases
      }
    }
};


vector<int> nnSetup;
vector< vector<double> > nnInput;
vector< vector<double> > nnTarget;
int trainCycles;

void initNNSetup()
{
  nnSetup.push_back(2);
  nnSetup.push_back(8);
  nnSetup.push_back(16);
  nnSetup.push_back(8);
  nnSetup.push_back(4);
  nnSetup.push_back(2);
  //nnSetup.push_back(1);
}

void initNNInput()
{
  for(int i=0; i<4; i++)
  {
    vector<double> tempVec;
    nnInput.push_back(tempVec);
  }

  //xor
  nnInput[0].push_back(0.0);
  nnInput[0].push_back(0.0);

  nnInput[1].push_back(0.0);
  nnInput[1].push_back(1.0);

  nnInput[2].push_back(1.0);
  nnInput[2].push_back(0.0);

  nnInput[3].push_back(1.0);
  nnInput[3].push_back(1.0);
}

void initNNTarget()
{
  for(int i=0; i<4; i++)
  {
    vector<double> tempVec;
    nnTarget.push_back(tempVec);
  }

  //xor
  nnTarget[0].push_back(0.0);

  nnTarget[1].push_back(1.0);

  nnTarget[2].push_back(1.0);

  nnTarget[3].push_back(0.0);
}

double initTraining()
{
  cout << "How often do you want nn to be trained?" << endl;
  cin >> trainCycles;

  cout << "Which learning rate do you want nn to be trained with?" << endl;
  double lR;  cin >> lR;  return lR;
}

void guessNN(NeuralNetwork tempNN, vector<double> input)
{
  vector<double> nnOutput = tempNN.feedForward(input);
  cout << "nnOutput = [";
  for(int i=0; i<nnOutput.size(); i++)
    cout << nnOutput[i] << ", ";
  cout << "]\n";
}

NeuralNetwork trainNN(NeuralNetwork tempNN)
{
  vector<double> vecInputTest1;
    vecInputTest1.push_back(1.0);
    vecInputTest1.push_back(0.0);
  vector<double> vecInputTest2;
    vecInputTest2.push_back(0.0);
    vecInputTest2.push_back(1.0);
  vector<double> vecTargetTest1;
    vecTargetTest1.push_back(0.5);
    vecTargetTest1.push_back(0.0);
  vector<double> vecTargetTest2;
    vecTargetTest2.push_back(0.0);
    vecTargetTest2.push_back(0.5);

  //for(int i=0; i<nnInput.size(); i++)
  //  guessNN(tempNN, nnInput[i]);

  guessNN(tempNN, vecInputTest1);
  guessNN(tempNN, vecInputTest2);

  cout << "wait for training..." << endl;
  for(int i=0; i<trainCycles; i++)
  {
    //int randInt = randomInt();
    //tempNN.train(nnInput[randInt], nnTarget[randInt]);
    //for(int j=0; j<4; j++)
    //  tempNN.train(nnInput[j], nnTarget[j]);
    tempNN.train(vecInputTest1, vecTargetTest1);
    tempNN.train(vecInputTest2, vecTargetTest2);
  }
  cout << "trained nn " << trainCycles << " times with learning rate of " << tempNN.learningRate << endl;

  //for(int i=0; i<nnInput.size(); i++)
  //  guessNN(tempNN, nnInput[i]);

  guessNN(tempNN, vecInputTest1);
  guessNN(tempNN, vecInputTest2);

  return tempNN;
}

int main()
{
  cout << "\n\n";

  initNNSetup();
  initNNInput();
  initNNTarget();

  NeuralNetwork nn(nnSetup);
  cout << "created nn" << endl;

  nn.learningRate = initTraining();
  nn = trainNN(nn);

  //for(int i=0; i<nnInput.size(); i++)
    //guessNN(nn, nnInput[i]);

  cout << "\n\n";
  return 0;
}
