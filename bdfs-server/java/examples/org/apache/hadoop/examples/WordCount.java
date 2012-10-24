package org.apache.hadoop.examples;


import java.io.IOException;
import java.net.InetAddress;
import java.net.Socket;
import java.util.StringTokenizer;

import org.apache.hadoop.conf.Configuration;
import org.apache.hadoop.fs.Path;
import org.apache.hadoop.io.IntWritable;
import org.apache.hadoop.io.Text;
import org.apache.hadoop.mapreduce.Job;
import org.apache.hadoop.mapreduce.Mapper;
import org.apache.hadoop.mapreduce.Reducer;
import org.apache.hadoop.mapreduce.lib.input.FileInputFormat;
import org.apache.hadoop.mapreduce.lib.output.FileOutputFormat;
import org.apache.hadoop.util.GenericOptionsParser;

import trpc.Connection;

public class WordCount {

  public static class TokenizerMapper 
       extends Mapper<Object, Text, Text, IntWritable>{
    
    private final static IntWritable one = new IntWritable(1);
    private Text word = new Text();
      
    public void map(Object key, Text value, Context context
                    ) throws IOException, InterruptedException {
      StringTokenizer itr = new StringTokenizer(value.toString());
      while (itr.hasMoreTokens()) {
        word.set(itr.nextToken());
        context.write(word, one);
      }
    }
  }
  
  public static class IntSumReducer 
       extends Reducer<Text,IntWritable,Text,IntWritable> {
    private IntWritable result = new IntWritable();

    public void reduce(Text key, Iterable<IntWritable> values, 
                       Context context
                       ) throws IOException, InterruptedException {
      int sum = 0;
      for (IntWritable val : values) {
        sum += val.get();
      }
      result.set(sum);
      context.write(key, result);
    }
  }

  
  public static class ClientThread implements Runnable {
	    private Connection connection;
	    
	    ClientThread(Connection connection) {
	      this.connection = connection;
	    }
	   
	    @Override
	    public void run() {
	      try {
	        connection.runEventLoop();
	      } catch (Throwable e) {
	       // failed = true;
	        e.printStackTrace();
	      }
	    }
	  }
  
  public static Connection connection;
  public static void main(String[] args) throws Exception {
   Configuration conf = new Configuration();
   /*String[] otherArgs = new GenericOptionsParser(conf, args).getRemainingArgs();
   if (otherArgs.length != 2) {
     System.err.println("Usage: wordcount <in> <out>");
     System.exit(2);
   }
   */
   
   /*Starting the BDFS client-server*/
   InetAddress loopback = InetAddress.getByName(null);
   Socket socket = new Socket(loopback, 8000);
  	connection = new Connection(socket);
  	Thread clientThread = new Thread(new ClientThread(connection));
  	System.out.println("Starting the client");
  	clientThread.setName("clientThread");
  	//connection.setDefaultService(new TestService.toChannel());
  	clientThread.start();
  	socket.getChannel();
   
  	/*Set the Job config and mapper reducer classes*/
   Job job = new Job(conf, "word count");
   job.setJarByClass(WordCount.class);
   job.setMapperClass(TokenizerMapper.class);
   job.setCombinerClass(IntSumReducer.class);
   job.setReducerClass(IntSumReducer.class);
   job.setOutputKeyClass(Text.class);
   job.setOutputValueClass(IntWritable.class);
   /*FileInputFormat.addInputPath(job, new Path(otherArgs[0]));
   FileOutputFormat.setOutputPath(job, new Path(otherArgs[1]));
   */
   
   //FileInputFormat.setInputPaths(job, new Path(conf.get("fs.default.name")
   //														+"/testFile1"));
   
   System.out.println("conf getfs default name: "+conf.get("fs.default.name"));
   org.apache.hadoop.mapreduce.lib.input.FileInputFormat.setInputPaths(job, 
  		 							new Path(conf.get("fs.default.name")+"/x/p2"));
   org.apache.hadoop.mapreduce.lib.output.FileOutputFormat.setOutputPath(job, 
  		 							new Path("file:///home/hduser/hadoop-tmp/output"));
   
   System.exit(job.waitForCompletion(true) ? 0 : 1);
  }
  /*
  public static void main(String[] args) throws Exception {
    Configuration conf = new Configuration();
    String[] otherArgs = new GenericOptionsParser(conf, args).getRemainingArgs();
    if (otherArgs.length != 2) {
      System.err.println("Usage: wordcount <in> <out>");
      System.exit(2);
    }
    Job job = new Job(conf, "word count");
    job.setJarByClass(WordCount.class);
    job.setMapperClass(TokenizerMapper.class);
    job.setCombinerClass(IntSumReducer.class);
    job.setReducerClass(IntSumReducer.class);
    job.setOutputKeyClass(Text.class);
    job.setOutputValueClass(IntWritable.class);
    FileInputFormat.addInputPath(job, new Path(otherArgs[0]));
    FileOutputFormat.setOutputPath(job, new Path(otherArgs[1]));
    System.exit(job.waitForCompletion(true) ? 0 : 1);
  }
*/
}
