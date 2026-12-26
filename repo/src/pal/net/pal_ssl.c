#include "hps/container/hps_fixed_vec.h"
#include "hps/string/hps_fixed_str.h"
#include "hps/string/cstr.h"
#include "hps/memory/hps_memory.h"
#include "pal/net/pal_network_io.h"
#include <posapi.h>
#include "pal/sdk/sslapi.h"
#include "pal/device/pal_clock.h"
#include "pal/net/pal_ssl.h"
#include "hal/platform/hal_settings.h"
#include "diagnostics/debug.h"

int handleOfSslSocket = -1;
static int ssl_open(char *remote_addr, unsigned short remote_port, unsigned short local_port, long flag) {
	int s;
	int ret;
	struct net_sockaddr_in peer;

	hps_zero_obj(peer);
	if (0 != SockAddrSet((struct net_sockaddr*)&peer, remote_addr, remote_port)) {
		return -1;
	}
	if (0 > (s = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0))) {
		return s;
	}
	Netioctl(s, CMD_IO_SET, 0);
	Netioctl(s, CMD_TO_SET, 6*1000);
	switch (hal_settings.route()) {
	case HAL_ROUTE_LAN:
		RouteSetDefault(0);
		Netioctl(s, CMD_IF_SET, 0);
		break;
	case HAL_ROUTE_WIFI:
		RouteSetDefault(PAL_NET_ROUTE_WIFI);
		break;
	case HAL_ROUTE_CELLULAR:
		RouteSetDefault(PAL_NET_ROUTE_CELLULAR);
		break;
	default:
		break;
	}
	if (0 > (ret = NetConnect(s, (struct net_sockaddr*)&peer, sizeof(peer)))) {
		NetCloseSocket(s);
		return ret;
	}
	return s;
}
/*static int ssl_send(int s, void* buf, int size) { */
static int ssl_sending_data(int s, void* buf, int size) {
	int ret;
	if (0 > (ret = NetSend(s, buf, size, 0))) {
		/*Handle ERROR */
	}
	return ret;
}
static int ssl_recieve_data(int s, void* buf, int size) {
	int ret;
	if (0 > (ret = NetRecv(s, buf, size, 0))) {
		/*Handle ERROR */
	}
	return ret;
}
static int ssl_close(int s) {
	NetCloseSocket(s);
	return 0;
}

typedef SSL_NET_OPS network_operate_set;
network_operate_set networkOperateSet = {
	ssl_open,
	ssl_sending_data,
	ssl_recieve_data,
	ssl_close
};
/*================================================================================================================================= */
static int ssl_get_system_time(SYSTEM_TIME_T *t) {
#define BCD2I(v) ((((v)>>4) & 0xf)*10 + ((v) & 0xf))
	hps_vec_storage(tm, unsigned char, 7);

	pal_clock_read_bcd(tm);

	t->year = 2000 + BCD2I(tm[0]);
	t->month = BCD2I(tm[1]);
	t->day = BCD2I(tm[2]);
	t->hour = BCD2I(tm[3]);
	t->min = BCD2I(tm[4]);
	t->sec = BCD2I(tm[5]);
	t->zone.hour = 3;
	t->zone.min = 30;

	return 0;
}
static int ssl_get_random(unsigned char* buf, int len) {
	uchar value[8];
	int i;

	while (len > 0) {
		PciGetRandom(value);
		for (i = 0; i < 8 && len > 0; i++, len--, buf++) {
			*buf = value[i];
		}
	}
	return 0;
}
typedef SSL_SYS_OPS ssl_system_operation_set;
ssl_system_operation_set sslSystemOperationSet = {
	0, /*ssl_getSystemTime, */
	0, /*ssl_getRandom, */
	0,
	0
};
/*================================================================================================== */
/* Original PEM bytes, including NUL. C90 literals are limited to 509 bytes. */
static char _k_2[] = {
    77, 73, 73, 68, 78, 84, 67, 67, 65, 104, 50, 103, 65, 119, 73, 66, 65, 103,
    73, 66, 65, 68, 65, 78, 66, 103, 107, 113, 104, 107, 105, 71, 57, 119, 48, 66,
    65, 81, 85, 70, 65, 68, 66, 101, 77, 81, 115, 119, 67, 81, 89, 68, 86, 81,
    81, 71, 69, 119, 74, 74, 85, 106, 69, 80, 10, 77, 65, 48, 71, 65, 49, 85,
    69, 67, 66, 77, 71, 86, 69, 86, 73, 85, 107, 70, 79, 77, 81, 119, 119, 67,
    103, 89, 68, 86, 81, 81, 72, 69, 119, 78, 74, 85, 48, 77, 120, 68, 68, 65,
    75, 66, 103, 78, 86, 66, 65, 111, 84, 65, 50, 108, 122, 89, 122, 69, 76, 77,
    65, 107, 71, 10, 65, 49, 85, 69, 67, 120, 77, 67, 83, 86, 81, 120, 70, 84,
    65, 84, 66, 103, 78, 86, 66, 65, 77, 84, 68, 70, 78, 84, 84, 69, 74, 84,
    83, 85, 120, 66, 84, 108, 66, 80, 85, 122, 65, 101, 70, 119, 48, 120, 77, 68,
    65, 50, 77, 68, 103, 120, 77, 84, 85, 49, 77, 84, 108, 97, 10, 70, 119, 48,
    121, 77, 68, 65, 50, 77, 68, 85, 120, 77, 84, 85, 49, 77, 84, 108, 97, 77,
    70, 52, 120, 67, 122, 65, 74, 66, 103, 78, 86, 66, 65, 89, 84, 65, 107, 108,
    83, 77, 81, 56, 119, 68, 81, 89, 68, 86, 81, 81, 73, 69, 119, 90, 85, 82,
    85, 104, 83, 81, 85, 52, 120, 10, 68, 68, 65, 75, 66, 103, 78, 86, 66, 65,
    99, 84, 65, 48, 108, 84, 81, 122, 69, 77, 77, 65, 111, 71, 65, 49, 85, 69,
    67, 104, 77, 68, 97, 88, 78, 106, 77, 81, 115, 119, 67, 81, 89, 68, 86, 81,
    81, 76, 69, 119, 74, 74, 86, 68, 69, 86, 77, 66, 77, 71, 65, 49, 85, 69,
    10, 65, 120, 77, 77, 85, 49, 78, 77, 81, 108, 78, 74, 84, 69, 70, 79, 85,
    69, 57, 84, 77, 73, 73, 66, 73, 106, 65, 78, 66, 103, 107, 113, 104, 107, 105,
    71, 57, 119, 48, 66, 65, 81, 69, 70, 65, 65, 79, 67, 65, 81, 56, 65, 77,
    73, 73, 66, 67, 103, 75, 67, 65, 81, 69, 65, 10, 122, 71, 80, 56, 102, 53,
    110, 67, 116, 97, 65, 53, 50, 57, 116, 53, 78, 57, 117, 87, 47, 48, 97, 101,
    57, 98, 111, 57, 98, 118, 81, 97, 98, 119, 74, 80, 72, 57, 122, 109, 48, 116,
    77, 43, 56, 69, 108, 78, 78, 111, 111, 49, 90, 111, 101, 75, 103, 85, 114, 56,
    98, 50, 118, 115, 10, 105, 100, 112, 109, 114, 69, 69, 74, 76, 107, 78, 52, 97,
    67, 112, 48, 52, 106, 47, 80, 97, 76, 77, 106, 103, 48, 85, 103, 55, 115, 97,
    77, 54, 49, 86, 121, 57, 51, 80, 114, 119, 48, 71, 66, 106, 52, 121, 100, 89,
    111, 66, 98, 111, 84, 113, 116, 57, 73, 52, 107, 83, 82, 111, 118, 10, 82, 50,
    71, 79, 87, 52, 75, 119, 104, 78, 85, 87, 102, 43, 89, 108, 102, 99, 71, 75,
    121, 67, 84, 82, 86, 119, 43, 88, 55, 99, 48, 100, 48, 55, 114, 72, 69, 104,
    89, 113, 106, 43, 86, 54, 111, 75, 86, 85, 85, 76, 121, 116, 102, 105, 104, 71,
    101, 76, 103, 81, 82, 68, 69, 82, 10, 73, 118, 83, 90, 43, 53, 113, 70, 115,
    65, 101, 78, 106, 65, 117, 79, 74, 43, 115, 71, 53, 86, 56, 88, 52, 73, 47,
    115, 85, 68, 81, 43, 75, 111, 67, 81, 100, 109, 102, 72, 76, 74, 84, 121, 83,
    112, 77, 68, 77, 54, 67, 71, 57, 108, 77, 56, 76, 83, 53, 48, 81, 53, 88,
    106, 10, 83, 122, 121, 109, 120, 109, 89, 69, 47, 86, 74, 110, 76, 85, 56, 48,
    53, 107, 86, 85, 87, 75, 118, 89, 117, 97, 43, 109, 65, 122, 97, 100, 65, 52,
    78, 99, 97, 76, 102, 98, 69, 56, 111, 56, 114, 114, 49, 75, 54, 119, 81, 76,
    116, 72, 98, 86, 82, 111, 89, 75, 113, 100, 72, 55, 10, 119, 105, 65, 80, 102,
    84, 50, 112, 105, 111, 105, 51, 72, 66, 51, 57, 70, 112, 89, 100, 54, 81, 73,
    68, 65, 81, 65, 66, 77, 65, 48, 71, 67, 83, 113, 71, 83, 73, 98, 51, 68,
    81, 69, 66, 66, 81, 85, 65, 65, 52, 73, 66, 65, 81, 65, 107, 107, 109, 66,
    105, 121, 121, 81, 49, 10, 87, 103, 84, 47, 77, 86, 53, 49, 53, 109, 90, 73,
    53, 52, 85, 72, 111, 107, 105, 65, 87, 51, 119, 49, 75, 88, 113, 98, 57, 88,
    109, 67, 75, 71, 104, 81, 49, 108, 77, 121, 52, 89, 109, 107, 120, 98, 99, 102,
    65, 85, 47, 90, 73, 49, 53, 56, 100, 76, 115, 119, 117, 80, 89, 105, 10, 79,
    51, 71, 113, 105, 50, 49, 118, 48, 108, 71, 106, 53, 73, 89, 71, 43, 83, 117,
    88, 50, 71, 121, 118, 71, 48, 117, 79, 57, 107, 110, 86, 106, 77, 57, 80, 102,
    43, 90, 86, 82, 78, 78, 100, 75, 108, 73, 104, 98, 75, 69, 78, 85, 74, 49,
    55, 69, 88, 50, 57, 88, 117, 121, 72, 10, 79, 82, 78, 74, 109, 113, 110, 50,
    116, 67, 111, 50, 110, 118, 117, 86, 54, 52, 68, 89, 52, 114, 52, 53, 68, 73,
    43, 114, 74, 86, 52, 109, 122, 49, 117, 83, 111, 78, 81, 103, 54, 83, 66, 117,
    56, 69, 83, 73, 47, 77, 69, 115, 52, 66, 66, 76, 78, 113, 86, 47, 106, 119,
    43, 66, 10, 99, 105, 109, 87, 65, 52, 121, 70, 55, 111, 118, 54, 98, 51, 89,
    120, 68, 86, 73, 47, 48, 121, 52, 74, 81, 81, 106, 101, 99, 103, 100, 105, 104,
    50, 66, 109, 119, 97, 50, 109, 98, 53, 86, 85, 103, 70, 75, 87, 78, 122, 110,
    111, 49, 85, 110, 84, 55, 85, 107, 51, 76, 115, 86, 52, 10, 79, 77, 120, 85,
    108, 89, 55, 117, 99, 83, 117, 72, 80, 97, 50, 102, 106, 105, 106, 111, 55, 83,
    105, 90, 69, 84, 72, 79, 73, 101, 70, 89, 75, 52, 100, 86, 68, 101, 99, 52,
    57, 80, 85, 100, 102, 68, 114, 97, 117, 75, 47, 109, 83, 75, 98, 103, 114, 109,
    72, 109, 122, 82, 47, 117, 10, 84, 73, 119, 53, 56, 72, 53, 98, 81, 55, 107,
    78, 10, 0
};
void ssl_init() {
	SslSetNetOps(&networkOperateSet);
	SslSetSysOps(&sslSystemOperationSet); 
}
int ssl_connect(char* szAddr, short n_port) {
	int ret;
	hps_cstr_field(k_buff, 2047);
	
	SSL_BUF_T certificate[2];
	LOG_DBG(LOG_MOD_SSL, "szAddr: %s", szAddr);
	LOG_DBG(LOG_MOD_SSL, "nPort: %hd", n_port);


	/*DEBUG("ssl connect"); */

	if (handleOfSslSocket < 0) {
		LOG_MARK(LOG_MOD_SSL);
		ssl_init();
		if (0 > (handleOfSslSocket = SslCreate())) {
			LOG_MARK(LOG_MOD_SSL);

			ret = handleOfSslSocket;
			goto err;
		}
		if (0 >= (ret = SslDecodePem(_k_2, hps_cstr_length(_k_2), (char*)k_buff, 2048))) {
			LOG_MARK(LOG_MOD_SSL);
			goto err;
		}
		certificate[0].size = ret;
		certificate[0].ptr = k_buff;
		if (ret = SslCertsSet(handleOfSslSocket, certificate, 1, 0, 0, 0, 0)) {
			LOG_MARK(LOG_MOD_SSL);
			goto err;
		}
	}
	if (0 > (ret = SslConnect(handleOfSslSocket, szAddr, n_port, 0, 0))) {
		if (ret == -ERR_SSL_CONNECTED) {
			LOG_MARK(LOG_MOD_SSL);
			ret = 0;
		}
		else {
			LOG_MARK(LOG_MOD_SSL);
			goto err;
		}
	}
	LOG_MARK(LOG_MOD_SSL);
	return 0;
err:
	if (handleOfSslSocket >= 0) {
		LOG_MARK(LOG_MOD_SSL);
		SslClose(handleOfSslSocket);
		handleOfSslSocket = -1;
	}
	LOG_DBG(LOG_MOD_SSL, "ret: %d", ret);
	return ret;
}
/*///////////////////////////PAx Functions///////////////// */
/*
static char pos_cert_pem[] = {
"MIIDNTCCAh2gAwIBAgIBADANBgkqhkiG9w0BAQUFADBeMQswCQYDVQQGEwJJUjEP\n"	// 1
"MA0GA1UECBMGVEVIUkFOMQwwCgYDVQQHEwNJU0MxDDAKBgNVBAoTA2lzYzELMAkG\n"	// 2
"A1UECxMCSVQxFTATBgNVBAMTDFNTTEJTSUxBTlBPUzAeFw0xMDA2MDgxMTU1MTla\n"	// 3
"Fw0yMDA2MDUxMTU1MTlaMF4xCzAJBgNVBAYTAklSMQ8wDQYDVQQIEwZURUhSQU4x\n"	// 4
"DDAKBgNVBAcTA0lTQzEMMAoGA1UEChMDaXNjMQswCQYDVQQLEwJJVDEVMBMGA1UE\n"	// 5
"AxMMU1NMQlNJTEFOUE9TMIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA\n"	// 6
"zGP8f5nCtaA529t5N9uW/0ae9bo9bvQabwJPH9zm0tM+8ElNNoo1ZoeKgUr8b2vs\n"	// 7
"idpmrEEJLkN4aCp04j/PaLMjg0Ug7saM61Vy93Prw0GBj4ydYoBboTqt9I4kSRov\n"	// 8
"R2GOW4KwhNUWf+YlfcGKyCTRVw+X7c0d07rHEhYqj+V6oKVUULytfihGeLgQRDER\n"	// 9
"IvSZ+5qFsAeNjAuOJ+sG5V8X4I/sUDQ+KoCQdmfHLJTySpMDM6CG9lM8LS50Q5Xj\n"	//10
"SzymxmYE/VJnLU805kVUWKvYua+mAzadA4NcaLfbE8o8rr1K6wQLtHbVRoYKqdH7\n"	//11
"wiAPfT2pioi3HB39FpYd6QIDAQABMA0GCSqGSIb3DQEBBQUAA4IBAQAkkmBiyyQ1\n"	//12
"WgT/MV515mZI54UHokiAW3w1KXqb9XmCKGhQ1lMy4YmkxbcfAU/ZI158dLswuPYi\n"	//13
"O3Gqi21v0lGj5IYG+SuX2GyvG0uO9knVjM9Pf+ZVRNNdKlIhbKENUJ17EX29XuyH\n"	//14
"ORNJmqn2tCo2nvuV64DY4r45DI+rJV4mz1uSoNQg6SBu8ESI/MEs4BBLNqV/jw+B\n"	//15
"cimWA4yF7ov6b3YxDVI/0y4JQQjecgdih2Bmwa2mb5VUgFKWNzno1UnT7Uk3LsV4\n"	//16
"OMxUlY7ucSuHPa2fjijo7SiZETHOIeFYK4dVDec49PUdfDrauK/mSKbgrmHmzR/u\n"	//17
"TIw58H5bQ7kN\n"														//18
};
static int net_send(int net_hd, void *buf, int size)
{
	int ret;
	ret  = NetSend(net_hd, buf, size, 0);

	if (ret < 0)
	{
		switch (ret)
		{
		case NET_ERR_TIMEOUT:
			return -ERR_SSL_TIMEOUT;
		default:
			return ret;

		}
	}

	return ret;
}

static int net_recv(int net_hd, void *buf, int size)
{
	int ret = NetRecv(net_hd, buf, size, 0);

	if (ret < 0)
	{
		switch (ret)
		{
		case NET_ERR_TIMEOUT:
			return -ERR_SSL_TIMEOUT;
		default:
			return ret;
		}
	}

	return ret;
}

static int net_close(int net_hd)
{
	NetCloseSocket(net_hd);

	return 0;
}
SSL_NET_OPS  s80_ssl_ops=
{
	NULL,
	net_send,
	net_recv,
	net_close
};
static int net_open(char *remote_addr, short remote_port, short local_port, long flag)
{
	int iSocket;
	int iError; 
	struct net_sockaddr addr;

	iSocket = NetSocket(NET_AF_INET, NET_SOCK_STREAM, 0);

	if (iSocket < 0)
	{
		return iSocket;	// FAIL
	}

	hps_memset(&addr, 0, sizeof(addr));
	iError = SockAddrSet(&addr, remote_addr, remote_port);
	if (iError < 0)
	{
		NetCloseSocket(iSocket);
		return iError;
	}
	Netioctl(iSocket, CMD_TO_SET,  6*1000);
	iError = NetConnect(iSocket, &addr, sizeof(addr));

	if (iError < 0)
	{
		NetCloseSocket(iSocket);

		switch (iError)
		{
		case NET_ERR_TIMEOUT:
			return -ERR_SSL_TIMEOUT;
		case NET_ERR_RST:
			return -ERR_SSL_NET;
		default:
			return iError;
		}
	}
	return iSocket;
}
int OurServCertAck(CERT_INVAL_CODE reason)
{
	int ret;

	if(reason == CERT_ISSUER)
	{
		ret = 0;//ignore, conintue;
	}
	else
	{
		ret = -1;
	}

	return ret;

}
BYTE g_byInitSSL=true;
hps_cstr_define(g_pos_cer_buf, 2047);

int ssl_Connect(char* szAddr, short nPort) {
	int ret;
	int length;
	SSL_BUF_T  pos_cert;
	SSL_BUF_T  pos_certs[2];
	hps_cstr_define(szLen, 49);
	hps_cstr_define(szMessageCaption, 49);
	hps_cstr_define(szMessage, 49);

	{
		SSL_SYS_OPS s80_ssl_sys;
		s80_ssl_ops.net_open = net_open;
		SslSetNetOps(&s80_ssl_ops);
		hps_memset(&s80_ssl_sys, 0, sizeof(SSL_SYS_OPS));
		s80_ssl_sys.ServCertAck = OurServCertAck;
		SslSetSysOps(&s80_ssl_sys);	

		g_byInitSSL = false;
	}

	length = SslDecodePem(pos_cert_pem, hps_cstr_length(pos_cert_pem),
		g_pos_cer_buf, sizeof(g_pos_cer_buf));


	if (length <= 0)
	{
		return -1;
	}
	pos_cert.size = length;
	pos_cert.ptr = g_pos_cer_buf;
	
	handleOfSslSocket = SslCreate();
	
	if (handleOfSslSocket < 0)
	{
		return -1;
	}
	
	pos_certs[0] = pos_cert;
	//pos_certs[1] = pos_ca;
	
	ret = SslCertsSet(handleOfSslSocket, 0, 0, NULL, pos_certs, 1, NULL);

	ret = SslConnect(handleOfSslSocket, szAddr, nPort, 0, 0);
	
	if (ret < 0)
	{
		SslClose(handleOfSslSocket);
		return ret;
	}

	return 0;

}*/

/*int ssl_Send(char* pData, int cData) {
	int ret = SslSend(handleOfSslSocket, pData, cData);

	if (ret < 0) {
		//DEBUGDWORD(ret);
	}
	return ret;
}*/
int ssl_send(char *data, int length) {
    int sent = 0;

    if (!data || length <= 0) return -1;
    while (sent < length) {
        const int remaining = length - sent;
        const int got = SslSend(handleOfSslSocket, data + sent, remaining);
        if (got <= 0 || got > remaining) {
            return got < 0 ? got : -1;
        }
        sent += got;
    }
    return sent;
}

int ssl_recv(char *buffer, int capacity) {
    int received = 0;
    int expected = 2;
    int timeouts = 0;

    if (!buffer || capacity < 3) return -1;
    while (received < expected) {
        const int remaining = expected - received;
        const int got = SslRecv(handleOfSslSocket, buffer + received, remaining);
        if (got == -13 && ++timeouts < 2) {
            continue;
        }
        if (got <= 0 || got > remaining) {
            return got < 0 ? got : -1;
        }
        timeouts = 0;
        received += got;
        if (expected == 2 && received == 2) {
            expected = 2 + (int)(unsigned char)buffer[0] * 256 + (int)(unsigned char)buffer[1];
            if (expected <= 2 || expected > capacity) {
                return -1;
            }
        }
    }
    return received;
}


int ssl_disconnect() {
	if (handleOfSslSocket != -1) {
		SslClose(handleOfSslSocket);
		handleOfSslSocket = -1;
	}
	return true;
}

