#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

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
        data.push_back(vector<double>());
        for(int j=0; j<cols; j++)
          data[i].push_back(0);
      }
    }

    void randomize()
    {
      srand((int)time(NULL));
      for(int i=0; i<rows; i++)
        for(int j=0; j<cols; j++)
          data[i][j] = (double) rand() / RAND_MAX;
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

void testMatrixClass()
{
  Matrix m01(2,3);
  m01.print();

  m01.randomize();
  m01.print();

  Matrix m02 = Matrix::clone(m01);
  m02.print();

  Matrix m03 = Matrix::transpose(m02);
  m03.print();

  m03.addNumber(2.0);
  m03.print();

  Matrix m04 = Matrix::addNumber(m03, 2.0);
  m04.print();

  m04.addMatrix(m03);
  m04.print();

  Matrix m05 = Matrix::subtractMatrix(m04, m03);
  m05.print();

  m05.scaleByNumber(10.0);
  m05.print();

  Matrix m06 = Matrix::scaleByNumber(m05, 10.0);
  m06.print();

  Matrix m07(m06.rows,m06.cols);
  for(int i=0; i<m07.rows; i++)
    for(int j=0; j<m07.cols; j++)
      m07.data[i][j] = i*j;
  m07.print();

  Matrix m08 = Matrix::scaleByMatrix(m06, m07);
  m08.print();

  Matrix m09 = Matrix::transpose(m07);
  m09.print();

  Matrix m10 = Matrix::multiply(m07, m09);
  m10.print();

  vector<double> testVec1;
  testVec1.push_back(1);
  testVec1.push_back(2);
  testVec1.push_back(3);
  testVec1.push_back(4);
  testVec1.push_back(5);

  Matrix m11 = Matrix::fromVector(testVec1);
  m11.print();

  vector<double> testVec2 = Matrix::toVector(m11);
  cout << "testVec2 = [" << testVec2[0] << ", " << testVec2[1] << ", " << testVec2[2] << ", " << testVec2[3] << ", " << testVec2[4] << "]" << endl;
}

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

      learningRate = 0.1;

      //initialization of all weights
      for(int i=0; i<layers; i++)
      {
        weights.push_back(Matrix(nNodes[i+1], nNodes[i]));
        weights[i].randomize();
      }

      //initialization of all biases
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
      values.push_back(Matrix::fromVector(inputVec));

      for(int i=1; i<layers+1; i++) //looping through each layer
      {
        values.push_back(Matrix::multiply(weights[i-1], values[i-1]));
        values[i].addMatrix(biases[i-1]);                         //adding biases to sum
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

      Matrix target = Matrix::fromVector(targetVec); //converting targets in array to matrix
      //Matrix[] errors    = new Matrix[layers];   //stores error per layer
      //Matrix[] weights_t = new Matrix[layers];   //stores transposed weights (needed because of going backwards through NN for tweaking)
      //Matrix[] values_t  = new Matrix[layers+1]; //stores transposed values (needed because of going backwards through NN for tweaking)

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
        gradient.scaleByNumber(learningRate);                   //scaling gardient also by learning rate
        values_t[i-1] = Matrix::transpose(values[i-1]);                  //because of going backwards through NN matrices have to be transposed for calculation
        Matrix deltaWeights = Matrix::multiply(gradient, values_t[i-1]); //calculating tweaking differences
        weights[i-1].addMatrix(deltaWeights); //tweaking weights
        biases[i-1].addMatrix(gradient);      //tweaking biases
      }
    }
};

void testNeuralNetworkClass()
{
  vector<int> nnSetup;
  nnSetup.push_back(2);
  nnSetup.push_back(4);
  nnSetup.push_back(1);

  NeuralNetwork nn(nnSetup);
  cout << "set up nn" << endl;

  vector<double> nnInput;
  nnInput.push_back(0.0);
  nnInput.push_back(1.0);
  cout << "set up nnInput" << endl;

  vector<double> nnTarget;
  nnTarget.push_back(1.0);
  cout << "set up nnTarget" << endl;

  for(int i=0; i<100000; i++)
    nn.train(nnInput, nnTarget);
  cout << "trained nn 100,000 times" << endl;

  vector<double> nnOutput = nn.feedForward(nnInput);

  cout << "nnOutput = [";
  for(int i=0; i<nnOutput.size(); i++)
    cout << nnOutput[i] << ", ";
  cout << "]\n";
}

int main()
{

  cout << "\n\n-----/START/-----" << endl;

  cout << "\n\n/testMatrixClass/" << endl;
  testMatrixClass();
  cout << "\n\n/testNeuralNetworkClass/" << endl;
  testNeuralNetworkClass();

  cout << "-----/END/-----\n\n" << endl;
  return 0;
}
