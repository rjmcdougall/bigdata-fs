/* **********************************************************
 * Copyright 2008-2010 VMware, Inc.  All rights reserved. -- VMware Confidential
 * **********************************************************/

/*
 * sslVerifyError.h --
 *
 *	SSL verification errors.
 *
 */

#ifndef _SSLVERIFYERROR_H_
#define _SSLVERIFYERROR_H_

/*
 * Flags for SSL errors
 *
 * Specifies verification errors in certificates
 */
/*
 * Error codes for certificate validation
 */
#define SSL_CERT_ERROR_NONE                                     0LL
#define SSL_CERT_ERROR_SELF_SIGNED                              (1LL<<0)
#define SSL_CERT_ERROR_HOSTNAME_MISMATCH                        (1LL<<1)

// These flags mean that some certificate in the chain had the problem
#define SSL_CERT_ERROR_CHAIN_CERT_TIME_INVALID                  (1LL<<2)
#define SSL_CERT_ERROR_CHAIN_CERT_NOT_TIME_NESTED               (1LL<<3)
#define SSL_CERT_ERROR_CHAIN_CERT_REVOKED                       (1LL<<4)
#define SSL_CERT_ERROR_CHAIN_CERT_SIGNATURE_INVALID             (1LL<<5)
#define SSL_CERT_ERROR_CHAIN_CERT_NOT_VALID_FOR_USAGE           (1LL<<6)
#define SSL_CERT_ERROR_CHAIN_CERT_UNTRUSTED_ROOT                (1LL<<7)
#define SSL_CERT_ERROR_CHAIN_CERT_REVOCATION_STATUS_UNKNOWN     (1LL<<8)
#define SSL_CERT_ERROR_CHAIN_CERT_CYCLIC                        (1LL<<9)
#define SSL_CERT_ERROR_CHAIN_CERT_EXPLICIT_DISTRUST             (1LL<<10)
/*
 * These certificate flags are somewhat obscure, so for now, we will only
 * describe them for some certificate on the chain
 */
#define SSL_CERT_ERROR_CHAIN_CERT_INVALID_EXTENSION              (1LL<<11)
#define SSL_CERT_ERROR_CHAIN_CERT_INVALID_POLICY_CONSTRAINTS     (1LL<<12)
#define SSL_CERT_ERROR_CHAIN_CERT_INVALID_BASIC_CONSTRAINTS      (1LL<<13)
#define SSL_CERT_ERROR_CHAIN_CERT_INVALID_NAME_CONSTRAINTS       (1LL<<14)
#define SSL_CERT_ERROR_CHAIN_CERT_UNSUPPORTED_NAME_CONSTRAINT    (1LL<<15)
#define SSL_CERT_ERROR_CHAIN_CERT_UNDEFINED_NAME_CONSTRAINT      (1LL<<16)
#define SSL_CERT_ERROR_CHAIN_CERT_NOT_PERMITTED_NAME_CONSTRAINT  (1LL<<17)
#define SSL_CERT_ERROR_CHAIN_CERT_EXCLUDED_NAME_CONSTRAINT       (1LL<<18)
#define SSL_CERT_ERROR_CHAIN_CERT_OFFLINE_REVOCATION_STATUS      (1LL<<19)
#define SSL_CERT_ERROR_CHAIN_CERT_NO_ISSUANCE_CHAIN_POLICY       (1LL<<20)
#define SSL_CERT_ERROR_CHAIN_CERT_UNSUPPORTED_CRITICAL_EXTENSION (1LL<<21)

// These flags mean that the certificate being verified had the problem
#define SSL_CERT_ERROR_TIME_INVALID                             (1LL<<22)
#define SSL_CERT_ERROR_NOT_TIME_NESTED                          (1LL<<23)
#define SSL_CERT_ERROR_REVOKED                                  (1LL<<24)
#define SSL_CERT_ERROR_SIGNATURE_INVALID                        (1LL<<25)
#define SSL_CERT_ERROR_NOT_VALID_FOR_USAGE                      (1LL<<26)
#define SSL_CERT_ERROR_UNTRUSTED_ROOT                           (1LL<<27)
#define SSL_CERT_ERROR_REVOCATION_STATUS_UNKNOWN                (1LL<<28)
#define SSL_CERT_ERROR_CYCLIC                                   (1LL<<29)
#define SSL_CERT_ERROR_EXPLICIT_DISTRUST                        (1LL<<30)

#define SSL_CERT_ERROR_PARTIAL_CHAIN                            (1LL<<31)
#define SSL_CERT_ERROR_CTL_TIME_INVALID                         (1LL<<32)
#define SSL_CERT_ERROR_CTL_SIGNATURE_INVALID                    (1LL<<33)
#define SSL_CERT_ERROR_CTL_NOT_VALID_FOR_USAGE                  (1LL<<34)
#define SSL_CERT_ERROR_VERIFICATION_PROBLEM                     (1LL<<35)

// Default unknown error
#define SSL_CERT_ERROR_UNKNOWN                                 (1LL<<63)

/*
 * Type used to represent SSL error flags.
 */
typedef uint64 SSLVerifyErrorFlags;

#endif // ifndef _SSLVERIFYERROR_H_

