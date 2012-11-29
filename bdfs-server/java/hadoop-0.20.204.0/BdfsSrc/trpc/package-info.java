// Captain Proto -- Protobuf Object-capability RPC
// Copyright (c) 2009 Kenton Varda, Google Inc., and contributors
// http://capnproto.googlecode.com
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are
// met:
//
//     * Redistributions of source code must retain the above copyright
// notice, this list of conditions and the following disclaimer.
//     * Redistributions in binary form must reproduce the above
// copyright notice, this list of conditions and the following disclaimer
// in the documentation and/or other materials provided with the
// distribution.
//     * Neither the name of the Captain Proto project nor the names of its
// contributors may be used to endorse or promote products derived from
// this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

/**
 * <p><a href="http://capnproto.googlecode.com">Captain Proto</a> is an RPC
 * protocol based on <a href="http://protobuf.googlecode.com">Protocol
 * Buffers</a> and which implements
 * <a href="http://en.wikipedia.org/wiki/Capability-based_security">Capability-based
 * security</a>.
 *
 * <p>Captain Proto leverages the service definition format provided by Protocol
 * Buffers.  Please familiarize yourself with the
 * <a href="http://code.google.com/apis/protocolbuffers/docs/proto.html#services">language
 * documentation</a> and
 * <a href="http://code.google.com/apis/protocolbuffers/docs/reference/java-generated.html#service">Java
 * generated code</a> provided by Protocol Buffers before attempting to
 * understand the Captain Proto Java API.
 *
 * <p>Using Captain Proto involves the following steps:
 * <ul>
 *   <li>Client and server establish a network connection through normal means.
 *   <li>Each side creates a {@link capnproto.Connection} wrapping their end
 *       of the stream.
 *   <li>Each side optionally exports a "default service" on their connection,
 *       and receives the other side's default service from the connection.
 *   <li>Each side starts their connection's event loop.
 *   <li>One or both sides makes calls to the other's default service.  Calls
 *       must use {@link capnproto.RpcContext} as their RPC controller
 *       type.  The controller can be used to embed service references within
 *       request and responses.
 *   <li>???
 *   <li>Profit!
 * </ul>
 */
package trpc;
