
package org.apache.cassandra.cfs;

import java.net.*;
import java.io.*;

public class FsPermission {

  	public FsPermission(int mode) {
	}

        public FsPermission(short mode) { 
        }


        /**
         *    * Encode the object to a short.
         *       */
        public short toShort() {
                int s = 0;
                return (short)s;
        }

}


