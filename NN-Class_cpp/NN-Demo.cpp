#include "NeuralNetwork.cpp"

vector<int> nnSetup;
vector<vector<double> > nnInput, nnTarget;
vector<NeuralNetwork*> currentPopulation;
double lRate, mRate, mRange, outputScalar, numInputs, numOutputs;
bool continueTraining  = true;
bool continueEvolution = true;
int problemChoice, trainingCycles, populationSize, generations;


void xorProblem() {
  outputScalar = 1;
  nnSetup.clear();
  nnSetup.push_back(2);
  nnSetup.push_back(3);
  nnSetup.push_back(1);

  nnInput.reserve(4);
  nnTarget.reserve(4);
  for(int i=0; i<4; ++i) {
    vector<double> initVec;
    nnInput.push_back(initVec);
    nnTarget.push_back(initVec);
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

  cout << "initialized xor problem" << endl;
}


void colorBlob3x3() {
  outputScalar = 2;
  numInputs = 3*3;
  numOutputs = 2;

  nnInput.reserve(numInputs+1);
  nnTarget.reserve(numInputs+1);
  for(int i=0; i<numInputs+1; ++i) {
    vector<double> initVec;
    nnInput.push_back(initVec);
    nnTarget.push_back(initVec);
  }

  for(int i=0; i<numInputs; ++i)
    nnInput[0].push_back(0.0);
  nnTarget[0].push_back(-0.5);
  nnTarget[0].push_back(-0.5);

  for(int i=1; i<nnInput.size(); ++i) {
    for(int j=0; j<numInputs; ++j) {
      if(j == i-1) nnInput[i].push_back(2.0);
      else nnInput[i].push_back(0.0);
    }
    nnTarget[i].push_back((i-1)%3);
    nnTarget[i].push_back((int)((i-1)/3));
  }

  cout << "initialized color blob 3x3" << endl;
}


void colorBlob16x16() {
  outputScalar = 15;
  numInputs = 16*16;
  numOutputs = 2;

  nnInput.reserve(numInputs+1);
  nnTarget.reserve(numInputs+1);
  for(int i=0; i<numInputs+1; ++i) {
    vector<double> initVec;
    initVec.reserve(numInputs);
    nnInput.push_back(initVec);
    nnTarget.push_back(initVec);
  }

  for(int i=0; i<numInputs; ++i)
    nnInput[0].push_back(0.0);
  nnTarget[0].push_back(-0.5);
  nnTarget[0].push_back(-0.5);

  for(int i=1; i<nnInput.size(); ++i) {
    for(int j=0; j<numInputs; ++j) {
      if(j == i-1) nnInput[i].push_back(2.0);
      else nnInput[i].push_back(0.0);
    }
    nnTarget[i].push_back((i-1)%16);
    nnTarget[i].push_back((int)((i-1)/16));
  }

  cout << "initialized color blob 16x16" << endl;
}


void colorBlob32x32() {
  outputScalar = 31;
  numInputs = 32*32;
  numOutputs = 2;

  nnInput.reserve(numInputs+1);
  nnTarget.reserve(numInputs+1);
  for(int i=0; i<numInputs+1; ++i) {
    vector<double> initVec;
    initVec.reserve(numInputs);
    nnInput.push_back(initVec);
    nnTarget.push_back(initVec);
  }

  for(int i=0; i<numInputs; ++i)
    nnInput[0].push_back(0.0);
  nnTarget[0].push_back(-0.5);
  nnTarget[0].push_back(-0.5);

  for(int i=1; i<nnInput.size(); ++i) {
    for(int j=0; j<numInputs; ++j) {
      if(j == i-1) nnInput[i].push_back(2.0);
      else nnInput[i].push_back(0.0);
    }
    nnTarget[i].push_back((i-1)%32);
    nnTarget[i].push_back((int)((i-1)/32));
  }

  cout << "initialized color blob 32x32" << endl;
}


void initSetupData() {
  cout << "Which problem do you want to solve?\nchoose from:" << endl;
  cout << " xor            (0)" << endl;
  cout << " colorBlob3x3   (1)" << endl;
  cout << " colorBlob16x16 (2)" << endl;
  cout << " colorBlob32x32 (3)" << endl;
  cin >> problemChoice;
  switch (problemChoice) {
    case 0: xorProblem();     break;
    case 1: colorBlob3x3();   break;
    case 2: colorBlob16x16(); break;
    case 3: colorBlob32x32(); break;
  }
}


void initTraining() {
  cout << "How many cycles do you want the nn to be trained in?" << endl;
  cin >> trainingCycles;
  cout << "Which learning rate do you want the nn to be trained with?" << endl;
  cin >> lRate;
}


void checkContinueTraining() {
  cout << "Do you want to train the NN again? (y/n)" << endl;
  char choice;
  cin >> choice;
  continueTraining = false;
  if(choice == 'y') continueTraining = true;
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
}


void checkContinueEvolution() {
  cout << "Do you want to evolve the population again? (y/n)" << endl;
  char answer;
  cin >> answer;
  continueEvolution = false;
  if(answer == 'y') continueEvolution = true;
}


void trainChosen() {
  NeuralNetwork* nn;
  if(problemChoice == 0)
    nn = new NeuralNetwork(nnSetup);
  if(problemChoice > 0) {
    nn = new NeuralNetwork(numInputs, numOutputs);
    nn->setAlpha("tanh");
    nn->setOutputScalar(outputScalar);
  }
  cout << "neural network created" << endl;
  while(continueTraining){
    initTraining();
    nn->setLearningRate(lRate);
    cout << "before training:" << endl;
    nn->test(nnInput, nnTarget);
    nn->train(nnInput, nnTarget, trainingCycles);
    nn->test(nnInput, nnTarget);
    checkContinueTraining();
  }
}


void evolveChosen() {
  initPopulation();
  currentPopulation.reserve(populationSize);
  for(int i=0; i<populationSize; ++i) {
    if(problemChoice == 0) currentPopulation.push_back(new NeuralNetwork(nnSetup));
    if(problemChoice > 0) {
      currentPopulation.push_back(new NeuralNetwork(numInputs, numOutputs));
      currentPopulation[i]->setAlpha("tanh");
      currentPopulation[i]->setOutputScalar(outputScalar);
    }
  }
  cout << "population of " << populationSize << " members created" << endl;
  while(continueEvolution) {
    initEvolution();
    NeuralNetwork::evolveNNextGenerations(currentPopulation, nnInput, nnTarget, mRate, mRange, generations);
    currentPopulation[0]->test(nnInput, nnTarget);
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

  cout << "\n\n";
  return 0;
}
