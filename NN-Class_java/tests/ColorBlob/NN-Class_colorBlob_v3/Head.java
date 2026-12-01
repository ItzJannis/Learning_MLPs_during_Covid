import basis.*;
import java.awt.*;

public class Head extends Fenster implements KnopfLauscher
{
    private Knopf endButton, trainButton, testButton, resetButton;
    private ZahlenFeld z1, z2, z3;
    private BeschriftungsFeld text1, text2;
    
    private double[][] inputs;
    private double[][] targets;
    
    private int[] nodes;
    private NeuralNetwork nn;
    
    public Head(){ this.initGui(); }

    public void initGui() 
    {
        this.setzeGroesse(270,90);
        this.setzeTitel("Head");
        this.setzeHintergrundFarbe(Color.DARK_GRAY);
        
        
        endButton = new Knopf("end",210,50,50,30);
        endButton.setzeKnopfLauscher(this);
        
        trainButton = new Knopf("train",10,10,60,30);
        trainButton.setzeKnopfLauscher(this);
        
        testButton = new Knopf("test",10,50,60,30);
        testButton.setzeKnopfLauscher(this);
        
        resetButton = new Knopf("reset",107,50,60,30);
        resetButton.setzeKnopfLauscher(this);
        
        
        text1 = new BeschriftungsFeld("x",132,10,50,30);
        text1.setzeSchriftFarbe(Color.WHITE);
        
        text2 = new BeschriftungsFeld("/",194,10,50,30);
        text2.setzeSchriftFarbe(Color.WHITE);
        
        
        z1 = new ZahlenFeld(80,10,50,30);
        z1.setzeZahl(10);
        
        z2 = new ZahlenFeld(141,10,50,30);
        z2.setzeZahl(100);
        
        z3 = new ZahlenFeld(202,10,50,30);
        z3.setzeZahl(0.1);
        
        
        initNN();
        //xor();
        colorBlob2x2();
        //colorBlob3x3();
        System.out.println("\n new neural network \n");
    }

    public void initNN()
    {
        //colorBlob2x2
        nodes = new int[7];
        nodes[0] = 12;
        nodes[1] = 24;
        nodes[2] = 36;
        nodes[3] = 36;
        nodes[4] = 18;
        nodes[5] =  8;
        nodes[6] =  2;
        
        //colorBlob3x3
        // nodes = new int[8];
        // nodes[0] = 27; 
        // nodes[1] = 54; 
        // nodes[2] = 81;
        // nodes[3] = 81;
        // nodes[4] = 54;
        // nodes[5] = 27;
        // nodes[6] = 12;
        // nodes[7] =  2;
        
        //xor
        // nodes = new int[3];
        // nodes[0] = 2;
        // nodes[1] = 4;
        // nodes[2] = 1;
        
        nn = new NeuralNetwork(nodes);
    }
    
    public void trainNN(int n1, int n2)
    {
        nn.learningRate = z3.zahl();
        for(int i=0; i<n1; i++)
        {
            for(int j=0; j<n2; j++)
            {
                int r = (int)( Math.random() * inputs.length );
                nn.train(inputs[r], targets[r]);
                //changing learning rate over time here possible
            }
            colorBlob2x2();
            //colorBlob3x3();
            //changing learning rate over time here possible
        }
        System.out.println("trained "+(n1*n2)+" times with learnig rate of "+nn.learningRate+" \n");
    }
    
    public void guessNN()
    {
        double[] output;
        for(int i=0; i<inputs.length; i++)
        {
            output = nn.feedForward(inputs[i]);
            System.out.println("input["+i+"] => output: (x = "+output[0]+", y = "+output[1]+")");
            for(int j=0; j<output.length; j++)
            {
                if(output[j] <  0.5) output[j] = 0;
                if(output[j] >= 0.5) output[j] = 1;
            }
            System.out.println("input["+i+"] => output: (x = "+output[0]+", y = "+output[1]+")");
        }
    }
    
    private void xor()
    {
        inputs = new double[4][2];
        inputs[0][0] = 0; inputs[0][1] = 0; 
        inputs[1][0] = 0; inputs[1][1] = 1; 
        inputs[2][0] = 1; inputs[2][1] = 0; 
        inputs[3][0] = 1; inputs[3][1] = 1; 
            
        targets = new double[4][1];
        targets[0][0] = 0.0;
        targets[1][0] = 1.0;
        targets[2][0] = 1.0;
        targets[3][0] = 0.0;
    }
    
    private void colorBlob2x2()
    {
        int a = 250; //je höher a desto geringer nn.learningRate, da die Differenz der Werte kleiner wird, deshalb müssen die Gewichte feiner eingestellt werden
        double[][][] r = new double[4][4][3];
        for(int i=0; i<r.length; i++)
           for(int j=0; j<r[i].length; j++)
              for(int k=0; k<r[i][j].length; k++)
                 r[i][j][k] = Math.random()*a;
              
        double[][] inputs_ = 
        {
            //inputs_[0]
            {        255, r[0][0][1], r[0][0][2],      r[0][1][0], r[0][1][1], r[0][1][2],      
              r[0][2][0], r[0][2][1], r[0][2][2],      r[0][3][0], r[0][3][1], r[0][3][2]  },
            //inputs_[1]
            { r[1][0][0], r[1][0][1], r[1][0][2],             255, r[1][1][1], r[1][1][2],      
              r[1][2][0], r[1][2][1], r[1][2][2],      r[1][3][0], r[1][3][1], r[1][3][2]  },
            //inputs_[2]
            { r[2][0][0], r[2][0][1], r[2][0][2],      r[2][1][0], r[2][1][1], r[2][1][2],
                     255, r[2][2][1], r[2][2][2],      r[2][3][0], r[2][3][1], r[2][3][2]  },
            //inputs_[3]
            { r[3][0][0], r[3][0][1], r[3][0][2],      r[3][1][0], r[3][1][1], r[3][1][2],      
              r[3][2][0], r[3][2][1], r[3][2][2],             255, r[3][3][1], r[3][3][2]  }
        };
            
        double[][] targets_ = 
        {
            { 0, 0 }, //targets_[0] = oben  links
            { 0, 1 }, //targets_[1] = oben  rechts
            { 1, 0 }, //targets_[2] = unten links
            { 1, 1 }, //targets_[3] = unten rechts
        };
        
        inputs = inputs_;
        targets = targets_;
    }
    
    private void colorBlob3x3()
    {
        int a = 200; //je höher a desto geringer nn.learningRate, da die Differenz der Werte kleiner wird, deshalb müssen die Gewichte feiner eingestellt werden
        double[][][] r = new double[9][9][3];
        for(int i=0; i<r.length; i++)
           for(int j=0; j<r[i].length; j++)
              for(int k=0; k<r[i][j].length; k++)
                 r[i][j][k] = Math.random()*a;
              
        double[][] inputs_ = 
        {
            //inputs_[0]
            {        255, r[0][0][1], r[0][0][2],      r[0][1][0], r[0][1][1], r[0][1][2],      r[0][2][0], r[0][2][1], r[0][2][2],
              r[0][3][0], r[0][3][1], r[0][3][2],      r[0][4][0], r[0][4][1], r[0][4][2],      r[0][5][0], r[0][5][1], r[0][5][2], 
              r[0][6][0], r[0][6][1], r[0][6][2],      r[0][7][0], r[0][7][1], r[0][7][2],      r[0][8][0], r[0][8][1], r[0][8][2]  },
            //inputs_[1]
            { r[1][0][0], r[1][0][1], r[1][0][2],             255, r[1][1][1], r[1][1][2],      r[1][2][0], r[1][2][1], r[1][2][2],
              r[1][3][0], r[1][3][1], r[1][3][2],      r[1][4][0], r[1][4][1], r[1][4][2],      r[1][5][0], r[1][5][1], r[1][5][2], 
              r[1][6][0], r[1][6][1], r[1][6][2],      r[1][7][0], r[1][7][1], r[1][7][2],      r[1][8][0], r[1][8][1], r[1][8][2]  },
            //inputs_[2]
            { r[2][0][0], r[2][0][1], r[2][0][2],      r[2][1][0], r[2][1][1], r[2][1][2],             255, r[2][2][1], r[2][2][2],
              r[2][3][0], r[2][3][1], r[2][3][2],      r[2][4][0], r[2][4][1], r[2][4][2],      r[2][5][0], r[2][5][1], r[2][5][2], 
              r[2][6][0], r[2][6][1], r[2][6][2],      r[2][7][0], r[2][7][1], r[2][7][2],      r[2][8][0], r[2][8][1], r[2][8][2]  },
            //inputs_[3]
            { r[3][0][0], r[3][0][1], r[3][0][2],      r[3][1][0], r[3][1][1], r[3][1][2],      r[3][2][0], r[3][2][1], r[3][2][2],
                     255, r[3][3][1], r[3][3][2],      r[3][4][0], r[3][4][1], r[3][4][2],      r[3][5][0], r[3][5][1], r[3][5][2], 
              r[3][6][0], r[3][6][1], r[3][6][2],      r[3][7][0], r[3][7][1], r[3][7][2],      r[3][8][0], r[3][8][1], r[3][8][2]  },
            //inputs_[4]
            { r[4][0][0], r[4][0][1], r[4][0][2],      r[4][1][0], r[4][1][1], r[4][1][2],      r[4][2][0], r[4][2][1], r[4][2][2],
              r[4][3][0], r[4][3][1], r[4][3][2],             255, r[4][4][1], r[4][4][2],      r[4][5][0], r[4][5][1], r[4][5][2], 
              r[4][6][0], r[4][6][1], r[4][6][2],      r[4][7][0], r[4][7][1], r[4][7][2],      r[4][8][0], r[4][8][1], r[4][8][2]  },
            //inputs_[5]
            { r[5][0][0], r[5][0][1], r[5][0][2],      r[5][1][0], r[5][1][1], r[5][1][2],      r[5][2][0], r[5][2][1], r[5][2][2],
              r[5][3][0], r[5][3][1], r[5][3][2],      r[5][4][0], r[5][4][1], r[5][4][2],             255, r[5][5][1], r[5][5][2], 
              r[5][6][0], r[5][6][1], r[5][6][2],      r[5][7][0], r[5][7][1], r[5][7][2],      r[5][8][0], r[5][8][1], r[5][8][2]  },
            //inputs_[6]
            { r[6][0][0], r[6][0][1], r[0][0][2],      r[6][1][0], r[6][1][1], r[6][1][2],      r[6][2][0], r[6][2][1], r[6][2][2],
              r[6][3][0], r[6][3][1], r[0][3][2],      r[6][4][0], r[6][4][1], r[6][4][2],      r[6][5][0], r[6][5][1], r[6][5][2], 
                     255, r[6][6][1], r[0][6][2],      r[6][7][0], r[6][7][1], r[6][7][2],      r[6][8][0], r[6][8][1], r[6][8][2]  },
            //inputs_[7]
            { r[7][0][0], r[7][0][1], r[7][0][2],      r[7][1][0], r[7][1][1], r[7][1][2],      r[7][2][0], r[7][2][1], r[7][2][2],
              r[7][3][0], r[7][3][1], r[7][3][2],      r[7][4][0], r[7][4][1], r[7][4][2],      r[7][5][0], r[7][5][1], r[7][5][2], 
              r[7][6][0], r[7][6][1], r[7][6][2],             255, r[7][7][1], r[7][7][2],      r[7][8][0], r[7][8][1], r[7][8][2]  },
            //inputs_[8]
            { r[8][0][0], r[8][0][1], r[8][0][2],      r[8][1][0], r[8][1][1], r[8][1][2],      r[8][2][0], r[8][2][1], r[8][2][2],
              r[8][3][0], r[8][3][1], r[8][3][2],      r[8][4][0], r[8][4][1], r[8][4][2],      r[8][5][0], r[8][5][1], r[8][5][2], 
              r[8][6][0], r[8][6][1], r[8][6][2],      r[8][7][0], r[8][7][1], r[8][7][2],             255, r[8][8][1], r[8][8][2]  }
        };
            
        double[][] targets_ = 
        {
            {   0,   0 }, //targets_[0] = oben links
            {   0, 0.5 }, //targets_[1] = oben mitte
            {   0,   1 }, //targets_[2] = oben rechts
            { 0.5,   0 }, //targets_[3] = mitte links
            { 0.5, 0.5 }, //targets_[4] = mitte mitte
            { 0.5,   1 }, //targets_[5] = mitte rechts
            {   1,   0 }, //targets_[6] = unten links
            {   1, 0.5 }, //targets_[7] = unten mitte
            {   1,   1 }, //targets_[8] = unten rechts
        };
        
        inputs = inputs_;
        targets = targets_;
    }
    
    @Override
    public void bearbeiteKnopfDruck(Knopf k)
    {
             if (k == endButton)   this.gibFrei(); 
        else if (k == trainButton) trainNN(z1.ganzZahl(), z2.ganzZahl()); 
        else if (k == testButton)  
        { 
            guessNN(); 
            System.out.println(); 
        }
        else if (k == resetButton) 
        { 
            initNN(); 
            //xor();
            colorBlob2x2();
            //colorBlob3x3(); 
            System.out.println("\n new neural network \n");
        }
    }
}
