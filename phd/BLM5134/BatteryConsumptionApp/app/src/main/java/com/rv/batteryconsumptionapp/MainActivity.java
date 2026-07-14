package com.rv.batteryconsumptionapp;

import android.content.Context;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.os.Bundle;
import android.util.Log;
import android.widget.TextView;

import java.util.Collections;

import androidx.appcompat.app.AppCompatActivity;

import java.util.ArrayList;
import java.util.List;

public class MainActivity extends AppCompatActivity implements SensorEventListener {

    private static final String TAG = "MainActivity";

    Sensor accelerometer;
    private SensorManager sensorManager;

    List<Double> rawValues = new ArrayList<Double>();
    List<double[]> featureList = new ArrayList<double[]>();

    int counter = 0;
    long startTime = 0;

    double SignalVectorMagnitude = 0.0;

    TextView tv0;
    TextView tv1;
    TextView tv2;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        tv0 = findViewById(R.id.textView0);
        tv1 = findViewById(R.id.textView1);
        tv2 = findViewById(R.id.textView2);

        // Start keeping time for sensor data
        startTime = System.currentTimeMillis();

        sensorManager = (SensorManager) getSystemService(Context.SENSOR_SERVICE);
        accelerometer = sensorManager.getDefaultSensor(Sensor.TYPE_ACCELEROMETER);

        sensorManager.registerListener(MainActivity.this, accelerometer, SensorManager.SENSOR_DELAY_NORMAL);
        //Log.d(TAG, "Registered accelerometer listener");
    }

    @Override
    public void onSensorChanged(SensorEvent sensorEvent) {
        double newReading = Math.sqrt(
                sensorEvent.values[0]*sensorEvent.values[0] +
                sensorEvent.values[1]*sensorEvent.values[1] +
                sensorEvent.values[2]*sensorEvent.values[2]
        );

        // Apply a simple averaging filter
        SignalVectorMagnitude += (newReading - SignalVectorMagnitude) / 4.0;
        tv0.setText("SVM: " + SignalVectorMagnitude);

        double elapsedTime = System.currentTimeMillis() - startTime;
        if (elapsedTime > counter * 1000) {

            // Calculate features
            double max = Collections.max(rawValues);
            double min = Collections.min(rawValues);
            double mean = mean(rawValues);
            double median = median(rawValues);
            double stdDev = stdDev(rawValues);

            double[] features = new double[5];
            features[0] = max;
            features[1] = min;
            features[2] = mean;
            features[3] = median;
            features[4] = stdDev;

            ThresholdingClassifier(mean);
            KNNClassifier(mean);

            featureList.add(features);

            rawValues.clear();
            counter++;
        }

        rawValues.add(SignalVectorMagnitude);

    }

    public void onAccuracyChanged(Sensor sensor, int i) {

    }

    private void ThresholdingClassifier(double magnitude) {
        if (magnitude > 11.0992f) {
            //Log.d(TAG, "THRESHOLD: Falling");
            tv1.setText("THRESH Result: Falling");
        } else {
            //Log.d(TAG, "THRESHOLD: Not falling");
            tv1.setText("THRESH Result: Not falling");
        }
    }

    double[] knnDataset_values = new double[] {
            9.796032178,9.82202671,9.853863902,9.809779898,9.881256051,9.792205184,9.803987444,9.863047037,9.82203715,9.806632467,
            12.49167893,12.38059853,12.47195113,12.40652076,12.37312475,12.40636506,12.41842122,12.37176035,12.44012342,12.46336552
    };

    int[] knnDataset_classes = new int[] {
            0,0,0,0,0,0,0,0,0,0,
            1,1,1,1,1,1,1,1,1,1
    };

    private void KNNClassifier(double magnitude) {
        ArrayList<Double> neighborList = new ArrayList<Double>();

        for (int i = 0; i < knnDataset_values.length; i++) {
            neighborList.add(Math.abs(magnitude - knnDataset_values[i]));
        }

        ArrayList<Double> neighborList_temp = new ArrayList<Double>(neighborList);
        Collections.sort(neighborList);

        int[] indexes = new int[neighborList.size()];
        for (int n = 0; n < neighborList.size(); n++){
            indexes[n] = neighborList_temp.indexOf(neighborList.get(n));
        }

        int positiveCount = 0;
        int negativeCount = 0;

        for (int i = 0; i < 5; i++) {
            if (knnDataset_classes[indexes[i]] == 0) {
                positiveCount++;
            } else {
                negativeCount++;
            }
        }

        if (positiveCount > negativeCount) {
            tv2.setText("KNN Result: Not falling");
        } else {
            tv2.setText("KNN Result: Falling");
        }
    }

    private double mean(List <Double> dList) {
        double sum = 0;
        if(!dList.isEmpty()) {
            for (Double mark : dList) {
                sum += mark;
            }
            return sum / dList.size();
        }
        return sum;
    }

    public static double median(List<Double> a) {
        int n = a.size();

        // First we sort the array
        Collections.sort(a);

        // check for even case
        if (n % 2 != 0)
            return a.get(n/2);

        return a.get(n - 1) / 2.0 + a.get(n / 2) / 2.0;
    }

    public static double stdDev(List<Double> numArray) {
        double sum = 0.0, standardDeviation = 0.0;
        int length = numArray.size();

        for(double num : numArray) {
            sum += num;
        }

        double mean = sum/length;

        for(double num: numArray) {
            standardDeviation += Math.pow(num - mean, 2);
        }

        return Math.sqrt(standardDeviation/length);
    }
}
