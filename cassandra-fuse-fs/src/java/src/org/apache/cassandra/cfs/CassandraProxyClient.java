/**
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
package org.apache.cassandra.cfs;

import java.io.IOException;
import java.lang.reflect.InvocationTargetException;
import java.lang.reflect.Method;
import java.util.Arrays;
import java.util.List;
import java.util.Random;

import org.apache.cassandra.config.KSMetaData;
import org.apache.cassandra.thrift.*;
import org.apache.cassandra.utils.CircuitBreaker;
import org.apache.log4j.Logger;
import org.apache.thrift.TException;
import org.apache.thrift.transport.*;

/**
 * This wraps the underlying Cassandra thrift client and attempts to handle
 * disconnect, unavailable, timeout errors gracefully.
 *
 * On disconnect, if it cannot reconnect to the same host then it will use a
 * different host from the ring. After a successful connecting, the ring will be
 * refreshed.
 *
 * This incorporates the CircuitBreaker pattern so not to overwhelm the network
 * with reconnect attempts.
 *
 */
public class CassandraProxyClient implements java.lang.reflect.InvocationHandler
{

    private static final Logger logger  = Logger.getLogger(CassandraProxyClient.class);

    public enum ConnectionStrategy {
        RANDOM, ROUND_ROBIN, STICKY
    };
    
    
    /**
     * The initial host to create the proxy client.
     */
    private String              host;
    private int                 port;
    private final boolean       framed = false;
    /**
     * If true, randomly choose a server to connect after failure.
     * Otherwise, use round-robin mechanism.
     */
    private final ConnectionStrategy connectionStrategy = ConnectionStrategy.RANDOM;
    /**
     * The last successfully connected server.
     */
    private String				lastUsedHost;
    /**
     * Last time the ring was checked.
     */
    private long                lastPoolCheck;
    /**
     * A list holds all servers from the ring.
     */
    private List<TokenRange>    ring;

    /**
     * Cassandra thrift client.
     */
    private Cassandra.Client    client;

    /**
     * The key space to get the ring information from.
     */
    private String              ringKs;
    private CircuitBreaker      breaker = new CircuitBreaker(1, 1);

    /**
     * Random generator for randomized connection.
     */
    private Random random;

    /**
     * Last server tried in round-robin mechanism.
     */
    private int lastUsedConnIndex;

    /**
     * Maximum number of attempts when connection is lost.
     */
    private final int maxAttempts = 10;

    /**
     * Construct a proxy connection.
     *
     * @param host cassandra host
     * @param port cassandra port
     * @param framed framed connection
     * @param randomizeConnections true if randomly choosing a server when connection fails; false to use round-robin mechanism
     * @return a Brisk Client Interface
     * @throws IOException

     */
    public static Cassandra.Iface newProxyConnection(String host, int port, boolean framed, ConnectionStrategy connectionStrategy)
            throws IOException
    {
        TSocket socket = new TSocket(host, port);
        TTransport trans = framed ? new TFramedTransport(socket) : socket;
        try
        {
            trans.open();
        }
        catch (TTransportException e)
        {
            throw new IOException("unable to connect to server", e);
        }

        Cassandra.Client client = new Cassandra.Client(new TBinaryProtocol(trans));

        return client;
    }

    public Object invoke(Object proxy, Method m, Object[] args) throws Throwable
    {
        return null;
    }
}
