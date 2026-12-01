public class NeuralNetwork
{
    public int[] nNodes;        //stores number of nodes per layer
    public int layers;          //number of layers (inputs are not counted)
    public double learningRate; //rate of changes per tweak => pick a number out of I=]0;infinity[ (only <1 is useful) 
                                //(the smaller the learning rate the finer the changes)
    Matrix[] values;            //stores values/outputs of each layer
    Matrix[] weights;           //stores weights of each layer
    Matrix[] biases;            //stores biases of each layer
    
    public NeuralNetwork(int[] nodeArr)
    {
        nNodes = nodeArr;
        layers = nNodes.length-1;
        
        learningRate = 0.1;
        
        //initialization of all weights
        weights = new Matrix[layers];
        for(int i=0; i<layers; i++)
        {
            weights[i] = new Matrix(nNodes[i+1], nNodes[i]);
            weights[i].randomize();
        }
        
        //initialization of all biases
        biases = new Matrix[layers];
        for(int i=0; i<layers; i++)
        {
            biases[i] = new Matrix(nNodes[i+1], 1);
            biases[i].randomize();
        }
    }
    
    //activation function
    public double alpha(double x)
    {
        //SigmoidFunction: f(x) = 1 / ( 1 + e^(-x) )
        return (1 / (1 + Math.exp(-x)));
    }
    
    //dirivative of activation function
    public double dAlpha(double y)
    {
        return (y * (1 - y) );
        //return ( alpha(y) * ( 1 - alpha(y) ) );
    }
    
    public double[] feedForward(double[] inputArr) 
    {
        values = new Matrix[nNodes.length];
        
        values[0] = Matrix.fromArray(inputArr);
        
        for(int i=1; i<layers+1; i++) //looping through each layer
        {
            values[i] = Matrix.multiply(weights[i-1], values[i-1]); //weighted sum of all connections
            values[i].addMatrix(biases[i-1]);                       //adding biases to sum
            for(int j=0; j<values[i].rows; j++) 
                for(int k=0; k<values[i].cols; k++) 
                    values[i].data[j][k] = alpha(values[i].data[j][k]); //feeding each element through ativation function
        }

        
        double[] guess = Matrix.toArray(values[layers]); //outputs of output layer = guess of the NeuralNetwork for the given inputs 
        return guess;
    }
    
    public void train(double[] inputArr, double[] targetArr)
    {
        feedForward(inputArr);  
              
        Matrix target = Matrix.fromArray(targetArr); //converting targets in array to matrix
        
        Matrix[] errors    = new Matrix[layers];   //stores error per layer
        Matrix[] weights_t = new Matrix[layers];   //stores transposed weights (needed because of going backwards through NN for tweaking)
        Matrix[] values_t  = new Matrix[layers+1]; //stores transposed values (needed because of going backwards through NN for tweaking)
        
        for(int i=layers; i>0; i--) //going through the NN layers backwards for optimizing weights and biases
        {
           if(i==layers) errors[i-1] = Matrix.subtractMatrix(target, values[i]); //output's errors = target - outputs' outputs
           else                                                                     
           {
                weights_t[i] = Matrix.transpose(weights[i]);             //because of going backwards through NN matrices have to be transposed for calculation
                errors[i-1] = Matrix.multiply(weights_t[i], errors[i]);; //errors of hidden layers are proportional to their weight(=impact on final guess)
           }
           Matrix gradient = values[i];
           for(int j=0; j<gradient.rows; j++)                          
                for(int k=0; k<gradient.cols; k++)
                    gradient.data[j][k] = dAlpha(gradient.data[j][k]); //feeding each element through dirivative of activation function
                    
           gradient = Matrix.scaleByMatrix(gradient, errors[i-1]); //scaling gradient by their error for changes beeing proportional to it
           gradient.scaleByNumber(learningRate);                   //scaling gardient also by learning rate
           
           values_t[i-1] = Matrix.transpose(values[i-1]);                   //because of going backwards through NN matrices have to be transposed for calculation
           Matrix deltaWeights = Matrix.multiply(gradient, values_t[i-1]); //calculating tweaking differences
           
           weights[i-1].addMatrix(deltaWeights); //tweaking weights
            
           biases[i-1].addMatrix(gradient); //tweaking biases
        }
    }
}
