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
        xor_problem();
        //nxor_problem();
        System.out.println("\n new neural network \n");
    }

    public void initNN()
    {
        // nodes = new int[3];
        // nodes[0] = 2;
        // nodes[1] = 2;
        // nodes[2] = 1;
        nodes = new int[5];
        nodes[0] = 2;
        nodes[1] = 6;
        nodes[2] = 4;
        nodes[3] = 2;
        nodes[4] = 1;
        nn = new NeuralNetwork(nodes);
    }

    public void trainNN(int n1, int n2)
    {
        nn.learningRate = z3.zahl();
        for(int i=0; i<n1; i++)
        {
            for(int j=0; j<n2; j++)
            {
                int r = (int)( Math.random() * 4 );
                nn.train(inputs[r], targets[r]);
                //changing learning rate over time here possible
            }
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
            System.out.println("input["+i+"] => output: "+output[0]);
        }
    }

    private void xor_problem()
    {
        inputs = new double[4][2];
        inputs[0][0] = 0; inputs[0][1] = 0;
        inputs[1][0] = 0; inputs[1][1] = 1;
        inputs[2][0] = 1; inputs[2][1] = 0;
        inputs[3][0] = 1; inputs[3][1] = 1;

        targets = new double[4][1];
        targets[0][0] = 0;
        targets[1][0] = 1;
        targets[2][0] = 1;
        targets[3][0] = 0;
    }

    private void nxor_problem()
    {
        inputs = new double[4][2];
        inputs[0][0] = 0; inputs[0][1] = 0;
        inputs[1][0] = 0; inputs[1][1] = 1;
        inputs[2][0] = 1; inputs[2][1] = 0;
        inputs[3][0] = 1; inputs[3][1] = 1;

        targets = new double[4][1];
        targets[0][0] = 1;
        targets[1][0] = 0;
        targets[2][0] = 0;
        targets[3][0] = 1;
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
            xor_problem();
            //nxor_problem();
            System.out.println("\n new neural network \n");
        }
    }
}
