#!/usr/bin/python

import sys
import time
import subprocess
from subprocess import PIPE

#Parameters to change
NUM_COMPUTE_VMS = 12
TERASORT_INPUT_SIZE = 6000000
FINAL_OUT_FILENAME = 'HotSparesResults.txt'
NUM_ITER = 3

def startYarnDaemons():
	print "\nStarting Yarn Daemons...\n"
	subprocess.call(["bin/start-all.sh"])
	print "\nWaiting for 150s for NodeManager to get initialized..."
	subprocess.call(["sleep", "150"])
	#time.sleep(120)

def stopYarnDaemons():
        print "\nStopping Yarn Daemons...\n"
	p = subprocess.call(["bin/stop-all.sh"])
	print "\nWaiting for 60s for NodeManager to shutdown..."
	subprocess.call(["sleep", "60"])

def createNewConfig(orgConfig, key, newValue):
        configFile = open(orgConfig, 'r')
        vmwSiteFile = orgConfig.rstrip('.xml') + '-' + key + '-' + newValue + '.xml'
        newConfigFile = open(vmwSiteFile, 'w')

        nextLine = ''
        for line in configFile:
                if nextLine == '':
                        newConfigFile.write(line)
                else:
                        newConfigFile.write(nextLine)
                        nextLine = ''
                if key in line:
                        nextLine = '    <value>{updatedValue}</value>\n'.format(updatedValue=newValue)
        return vmwSiteFile

def getElapsedTime(logFileName):
        newf = open(logFileName, 'r')
	for line in newf:
		if 'elapsed' in line:
			#print line
			execTime = line.split()[2].rstrip('elapsed')
			return execTime

def copyConfigToNodeManager(newVmwSiteFile):
	cmd = "scp %s testNodeManager:/usr/local/hadoop/hadoop-poc/hadoop-common/hadoop-dist/target/hadoop-0.23.0/conf/vmw-site.xml" % newVmwSiteFile
	print cmd
	p = subprocess.Popen(cmd, shell=True)
	retCode = p.wait()

def runTerasort(logFile):
	p = subprocess.Popen(["time", "bin/hadoop", "jar", "hadoop-mapreduce-examples-0.23.0.jar", "terasort", "/user/hduser/terasort-input", "/user/hduser/terasort-output"], stdout=logFile, stderr=logFile)
	retCode = p.wait()
	
def runHadoopExpt(logFileName):
	print "\nRunning Hadoop Expt with output log file: " + logFileName + "...\n"
	logFile = open(logFileName, 'w')
	runTerasort(logFile)
	return getElapsedTime(logFileName)

def runResetRebootExpt(numComputeVMs, numHot):
	newVmwSiteFile = createNewConfig('conf/vmw-site-org.xml', 'vmw.computenode.alwayscleanup', 'true')
        vals = ['true', 'false']
        for j in range(len(vals)):
                stopYarnDaemons()
                print 'Cleanup by Reset (vs. Reboot): {value}'.format(value=vals[j])
                newVmwSiteFile = createNewConfig(newVmwSiteFile, 'vmw.computenode.cleanupbyreset', vals[j])
                copyConfigToNodeManager(newVmwSiteFile)
                startYarnDaemons()
                for i in range(NUM_ITER):
                        logFileName = "logs/ResetRebootExpt-" + vals[j] + "-" + str(numHot) + "-" + str(numComputeVMs) + "-" + str(i)
                        execTime = runHadoopExpt(logFileName)
                        finalOutFile = open(FINAL_OUT_FILENAME, 'a')
                        output = "Reset-" + vals[j] + " " + execTime + "\n";
                        finalOutFile.write(output)

def runHotSparesAndAlwaysCleanupExpt(numComputeVMs):
        cleanVals = ['true', 'false']
        for numHot in range(0, 3): #numComputeVMs+1):
		for j in range(len(cleanVals)):
			stopYarnDaemons()
			print 'Num hot VMs: {spares}'.format(spares=numHot) 
			print 'Alwayscleanup: {value}'.format(value=cleanVals[j])
			newVmwSiteFile = createNewConfig('conf/vmw-site-org.xml', 'vmw.computenode.hotspare.num', str(numHot))
			newVmwSiteFile = createNewConfig(newVmwSiteFile, 'vmw.computenode.alwayscleanup', cleanVals[j])
			copyConfigToNodeManager(newVmwSiteFile)
			startYarnDaemons()
			for i in range(NUM_ITER):
				logFileName = "logs/HotSparesCleanupExpt-" + cleanVals[j] + "-" + str(numHot) + "-" + str(numComputeVMs) + "-" + str(i)
				execTime = runHadoopExpt(logFileName)
				finalOutFile = open(FINAL_OUT_FILENAME, 'a', 0)
				output = "cleanup-" + cleanVals[j] + "-numHot-" + str(numHot) + " " + execTime + "\n";
				finalOutFile.write(output)
				finalOutFile.flush()

def runAlwaysCleanupExpt(numComputeVMs, numHot):
	vals = ['true', 'false']
	for j in range(len(vals)):
		stopYarnDaemons()
		print 'Alwayscleanup: {value}'.format(value=vals[j])
                newVmwSiteFile = createNewConfig('conf/vmw-site-org.xml', 'vmw.computenode.alwayscleanup', vals[j])
                copyConfigToNodeManager(newVmwSiteFile)
                startYarnDaemons()
                for i in range(NUM_ITER):
			logFileName = "logs/CleanupExpt-" + vals[j] + "-" + str(numHot) + "-" + str(numComputeVMs) + "-" + str(i)
                        execTime = runHadoopExpt(logFileName)
                        finalOutFile = open(FINAL_OUT_FILENAME, 'a')
                        output = "Cleanup-" + vals[j] + " " + execTime + "\n";
                        finalOutFile.write(output)

def runHotSparesExpt(numComputeVMs):
	for numHot in range(numComputeVMs+1):
		stopYarnDaemons()
		print 'Num hot VMs: {spares}'.format(spares=numHot) 
		newVmwSiteFile = createNewConfig('conf/vmw-site-org.xml', 'vmw.computenode.hotspare.num', str(numHot))
		copyConfigToNodeManager(newVmwSiteFile)
		startYarnDaemons()
		for i in range(NUM_ITER):
			logFileName = "logs/HotVMExpt-" + str(numHot) + "-" + str(numComputeVMs) + "-" + str(i)
			execTime = runHadoopExpt(logFileName)
			finalOutFile = open(FINAL_OUT_FILENAME, 'a')
			output = str(numHot) + " " + execTime + "\n";
			finalOutFile.write(output)

#Terasort input
def generateTerasortInput(size):
	p = subprocess.Popen(["time", "bin/hadoop", "jar", "hadoop-mapreduce-examples-0.23.0.jar", "teragen", str(size), "/user/hduser/terasort-input"], stdout=PIPE, stderr=PIPE)
	(out, err) = p.communicate()
	#subprocess.call(["bin/stop-all.sh"])

def generateInput():
#Terasort
	print 'Generating terasort input size: {size}'.format(size=TERASORT_INPUT_SIZE)
	generateTerasortInput(TERASORT_INPUT_SIZE)

def testPopen():
	p = subprocess.Popen(["sleep", str(5)], stdout=PIPE, stderr=PIPE)
	f = open('foo.txt', 'w')
	p = subprocess.Popen(["time", "ls", "-l"], stdout=f, stderr=f) 
	retcode = p.wait()
	#output = p.stdout.read()
	#(output, error) = p.communicate()
	#print output
        newf = open('foo.txt', 'r')
	for line in newf:
		#if line.find('0swaps') != -1:
		if 'elapsed' in line:
			print line
			execTime = line.split()[2].rstrip('elapsed')
			print execTime

def removeFinalOutFile():
	cmd = "rm -f " + FINAL_OUT_FILENAME
	print cmd
	p = subprocess.Popen(cmd, shell=True)
	retCode = p.wait()

def main():
	stopYarnDaemons()
	removeFinalOutFile()
	startYarnDaemons()

	print "Generating inputs..."
	generateInput()

	# Run expts...
	runHotSparesExpt(NUM_COMPUTE_VMS)
	runAlwaysCleanupExpt(NUM_COMPUTE_VMS, 4)
	runResetRebootExpt(NUM_COMPUTE_VMS, 4)
	runHotSparesAndAlwaysCleanupExpt(NUM_COMPUTE_VMS)

	stopYarnDaemons()

main()
