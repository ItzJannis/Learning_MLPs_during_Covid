
public class NeuralNetwork
{
    public int[] nNodes;
    public int layers;
    public double learningRate;
    Matrix[] weights;
    Matrix[] bias;
    
    public NeuralNetwork(int[] nodeArr)
    {
        nNodes = nodeArr;
        layers = nNodes.length-1;
        
        learningRate = 0.1;
        
        weights = new Matrix[layers];
        for(int i=0; i<layers; i++)
        {
            weights[i] = new Matrix(nNodes[i+1], nNodes[i]);
            weights[i].randomize();
        }
        
        bias = new Matrix[layers];
        for(int i=0; i<layers; i++)
        {
            bias[i] = new Matrix(nNodes[i+1], 1);
            bias[i].randomize();
        }
    }
    
    public double alpha(double x)
    {
        //SigmoidFunction: f(x) = 1 / ( 1 + e^(-x) )
        return (1 / (1 + Math.exp(-x)));
    }
    
    public double dAlpha(double y)
    {
        //derivative of alpha
        return (y * (1 - y) );
        //return ( alpha(y) * ( 1 - alpha(y) ) );
    }
    
    public double[] feedForward(double[] inputArr) 
    {
        Matrix[] values = new Matrix[nNodes.length];
        
        values[0] = Matrix.fromArray(inputArr);
            
        for(int i=1; i<layers+1; i++)
        {
            values[i] = Matrix.multiply(weights[i-1], values[i-1]);
            values[i].addMatrix(bias[i-1]);
            for(int j=0; j<values[i].rows; j++) 
                for(int k=0; k<values[i].cols; k++) 
                    values[i].data[j][k] = alpha(values[i].data[j][k]);
        }
        
        
        double[] guess = Matrix.toArray(values[layers]);        
        return guess;
    }
    
    public void train(double[] inputArr, double[] targetArr)
    {
        Matrix[] values = new Matrix[nNodes.length];
        
        values[0] = Matrix.fromArray(inputArr);
            
        for(int i=1; i<layers+1; i++)
        {
            values[i] = Matrix.multiply(weights[i-1], values[i-1]);
            values[i].addMatrix(bias[i-1]);
            for(int j=0; j<values[i].rows; j++) 
                for(int k=0; k<values[i].cols; k++) 
                    values[i].data[j][k] = alpha(values[i].data[j][k]);
        }
              
        
        
        Matrix target = Matrix.fromArray(targetArr);
        
        Matrix[] errors    = new Matrix[layers];
        Matrix[] weights_t = new Matrix[layers];
        Matrix[] values_t  = new Matrix[layers+1];
        
        for(int i=layers; i>0; i--)
        {
           if(i==layers) 
                errors[i-1] = Matrix.subtractMatrix(target, values[i]);
           else
           {
                weights_t[i] = Matrix.transpose(weights[i]);
                errors[i-1] = Matrix.multiply(weights_t[i], errors[i]);;
           }
           for(int j=0; j<values[i].rows; j++)
                for(int k=0; k<values[i].cols; k++)
                    values[i].data[j][k] = dAlpha(values[i].data[j][k]);
                    
           values[i] = Matrix.scaleByMatrix(values[i], errors[i-1]);
           values[i].scaleByNumber(learningRate);
           
           values_t[i-1] = Matrix.transpose(values[i-1]);
           Matrix deltaWeights = Matrix.multiply(values[i], values_t[i-1]);
           
           weights[i-1].addMatrix(deltaWeights);
           
           bias[i-1].addMatrix(values[i]);
        }
        
        // Matrix target = Matrix.fromArray(targetArr);
        
        // Matrix errorO = Matrix.subtractMatrix(target, output);
        
        // for(int i=0; i<output.rows; i++)
            // for(int j=0; j<output.cols; j++)
                // output.data[i][j] = dAlpha(output.data[i][j]);
                
        // output = Matrix.scaleByMatrix(output, errorO);
        // output.scaleByNumber(learningRate);        
        
        // Matrix hidden_t = Matrix.transpose(hidden);
        // Matrix deltaWeightsHO = Matrix.multiply(output, hidden_t);
        
        // weightsHO.addMatrix(deltaWeightsHO);
        
        
        
        // Matrix weightsHO_t = Matrix.transpose(weightsHO);
        // Matrix errorH = Matrix.multiply(weightsHO_t, errorO);
        
        // for(int i=0; i<hidden.rows; i++)
            // for(int j=0; j<hidden.cols; j++)
                // hidden.data[i][j] = dAlpha(hidden.data[i][j]);
                
        // hidden = Matrix.scaleByMatrix(hidden, errorH);        
        // output.scaleByNumber(learningRate);
        
        // Matrix input_t = Matrix.transpose(input);
        // Matrix deltaWeightsIH = Matrix.multiply(hidden, input_t);
        
        // weightsIH.addMatrix(deltaWeightsIH);
        
        
        
        
        
        // biasO.addMatrix(output);
        
        // biasH.addMatrix(hidden);
    }
}
