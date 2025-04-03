/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ping.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/04 17:44:29 by rahmed            #+#    #+#             */
/*   Updated: 2025/03/23 18:29:46 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/* Includes */
/* ************************************************************************** */
#include "ft_ping.h"

#include <math.h>		// pow, sqrt
#include <netinet/in.h> // sockaddr_in
#include <sys/socket.h> // socket, setsockopt
#include <arpa/inet.h>	// inet_pton
#include <netdb.h>		// gethostbyname

/* ************************************************************************** */
/* Private functions Prototypes */
/* ************************************************************************** */
static void FT_PrintICMPDetails(uint8_t *recvPkt, struct sockaddr_in *destAddr);
static void FT_PrintPingReply(struct sockaddr_in *destAddr);
static uint8_t FT_SocketInit(struct sockaddr_in *destAddr, int *sockfd);
static uint8_t FT_SendICMPRequest(int sockfd, struct sockaddr_in *destAddr);
static void FT_UpdateStats(void);
static uint8_t FT_ReceiveICMPReply(int sockfd, struct sockaddr_in *destAddr);
static uint16_t FT_Checksum(void *Pkt, int len);

/* ************************************************************************** */
/* Public functions */
/* ************************************************************************** */
uint8_t ft_ping(void)
{
	int sockfd;
	struct sockaddr_in destAddr;

	/* Initialize the socket */
	memset(&destAddr, 0, sizeof(destAddr));
	uint8_t status = FT_SocketInit(&destAddr, &sockfd);

	/* Print the PING header */
	if (status == STATUS_OK)
	{
		/* Send the ICMP ECHO_REQUEST packet */
		status = FT_SendICMPRequest(sockfd, &destAddr);
		if (status == STATUS_OK)
		{
			if (g_data.txCount == 1)
			{
				printf("ft_ping %s (%s): %d data bytes", g_data.host, inet_ntoa(destAddr.sin_addr), g_data.dataBytes);
				if (g_data.isVerbose)
					printf(", id 0x%04x = %u", g_data.pid, g_data.pid);
				printf("\n");
			}

			/* Receive the ICMP ECHO_REPLY packet */
			status = FT_ReceiveICMPReply(sockfd, &destAddr);

			/* Print the PING reply */
			if (status == STATUS_OK)
				FT_PrintPingReply(&destAddr);
		}
		close(sockfd);
	}
	return (status);
}

/* ************************************************************************** */
/* Private functions */
/* ************************************************************************** */
static void FT_PrintICMPDetails(uint8_t *recvPkt, struct sockaddr_in *destAddr)
{
	uint8_t sentBytes = g_data.dataBytes + g_data.icmpHeaderBytes;
	uint8_t replySize = g_data.replyBytes - g_data.ipHeaderBytes;
	printf("%u bytes from %s: Destination Net Unreachable\n", replySize, inet_ntoa(destAddr->sin_addr));

	if (g_data.isVerbose)
	{
		/* Extract IP header */
		uint8_t recvOffset = g_data.ipHeaderBytes + g_data.icmpHeaderBytes;
		struct iphdr *ipPkt = (struct iphdr *)(recvPkt + recvOffset);
		struct iphdr *ipAddrPkt = (struct iphdr *)(recvPkt + sizeof(struct iphdr) + g_data.icmpHeaderBytes);

		printf("IP Hdr Dump:\n");

		for (uint32_t i = recvOffset; i < recvOffset + g_data.ipHeaderBytes; i++)
		{
			if (i % 2 == 0)
				printf(" ");
			printf("%02x", recvPkt[i]);
		}
		printf("\n");

		printf("Vr HL TOS  Len   ID Flg  off TTL Pro  cks      Src      Dst     Data\n");
		printf(" %1x  %1x  %02x %04x %04x   %01x %04x  %02x  %02x %04x",
			   ipPkt->version, ipPkt->ihl, ipPkt->tos, ntohs(ipPkt->tot_len), ntohs(ipPkt->id),
			   /* Flags 3 bits MSB, Fragment offset 13 bits LSB */
			   (ntohs(ipPkt->frag_off) & MASK_3BITS_MSB_UINT16) >> OFFSET_13_BITS, ntohs(ipPkt->frag_off) & MASK_13BITS_LSB_UINT16,
			   ipPkt->ttl, ipPkt->protocol, ntohs(ipPkt->check));

		/* Encapsulated IP header */
		printf(" %s", inet_ntoa(*(struct in_addr *)&ipAddrPkt->saddr));
		printf("  %s\n", inet_ntoa(*(struct in_addr *)&ipAddrPkt->daddr));

		printf("ICMP: type %d, code %d, size %d, id 0x%04x, seq 0x%04x\n",
			   ICMP_ECHO, 0, sentBytes, g_data.pid, TX_COUNT_TO_SEQ_NUM(g_data.txCount));
	}
}

static void FT_PrintPingReply(struct sockaddr_in *destAddr)
{
	if (g_data.quiet)
		return;

	printf("%u bytes from %s: icmp_seq=%u ttl=%d time=%.3f ms",
		   g_data.dataBytes + g_data.icmpHeaderBytes, inet_ntoa(destAddr->sin_addr), TX_COUNT_TO_SEQ_NUM(g_data.txCount), g_data.RxTtl, (double)g_data.roundTripTime[TX_COUNT_TO_SEQ_NUM(g_data.txCount)]);

	if (g_data.isDuplicated)
		printf(" (DUP!)");
	printf("\n");
}

static uint8_t FT_SocketInit(struct sockaddr_in *destAddr, int *sockfd)
{
	uint8_t status = STATUS_OK;

	/* Create a raw socket with ICMP protocol */
	*sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (*sockfd < 0)
		return STATUS_ERROR;

	if ((setsockopt(*sockfd, SOL_SOCKET, SO_RCVTIMEO, (const char *)&g_data.wait, sizeof(g_data.wait)) != 0) ||
		(setsockopt(*sockfd, IPPROTO_IP, IP_TTL, &g_data.TxTtl, sizeof(g_data.TxTtl)) != 0) ||
		(setsockopt(*sockfd, IPPROTO_IP, IP_TOS, &g_data.tos, sizeof(g_data.tos)) != 0))
	{
		close(*sockfd);
		return STATUS_ERROR;
	}

	/* Resolve forward address IP or domain */
	struct addrinfo hints = {
		.ai_family = AF_INET,
		.ai_socktype = SOCK_RAW,
	};
	struct addrinfo *res;

	if (getaddrinfo(g_data.host, NULL, &hints, &res) != 0)
	{
		printf("ft_ping: unknown host\n");
		close(*sockfd);
		return STATUS_END;
	}

	/* Copy resolved IP Address */
	*destAddr = *(struct sockaddr_in *)res->ai_addr;
	freeaddrinfo(res);

	return (status);
}

static uint8_t FT_SendICMPRequest(int sockfd, struct sockaddr_in *destAddr)
{
	uint8_t status = STATUS_OK;

	size_t packetSize = g_data.icmpHeaderBytes + g_data.dataBytes;
	uint8_t packet[packetSize];

	/* Construct the ICMP header */
	struct icmphdr *icmpPkt = (struct icmphdr *)packet;

	/* Fill the packet Payload with Dummy data's (after the ICMP header) */
	memset(packet + g_data.icmpHeaderBytes, 0x42, g_data.dataBytes);

	/* Fill the ICMP packet header */
	icmpPkt->type = ICMP_ECHO; // ICMP ECHO REQUEST
	icmpPkt->code = 0;
	icmpPkt->un.echo.id = g_data.pid;								 // Process ID
	icmpPkt->un.echo.sequence = TX_COUNT_TO_SEQ_NUM(g_data.txCount); // Identify the packet

	/* Reset and Calculate the checksum of the filled ICMP ECHO_REQUEST packet */
	icmpPkt->checksum = 0;
	icmpPkt->checksum = FT_Checksum((uint16_t *)packet, packetSize);

	/* Get the send time */
	gettimeofday(&g_data.sendTime, NULL);

	/* Send the ICMP ECHO_REQUEST packet */
	if (sendto(sockfd, packet, packetSize, 0, (struct sockaddr *)destAddr, sizeof(*destAddr)) <= 0)
		status = STATUS_ERROR;

	return (status);
}

static void FT_UpdateStats(void)
{
	/* Get the receive time */
	struct timeval receiveTime;
	gettimeofday(&receiveTime, NULL);

	/* Calculate the round trip time */
	g_data.roundTripTime[TX_COUNT_TO_SEQ_NUM(g_data.txCount)] = (receiveTime.tv_sec - g_data.sendTime.tv_sec) * 1000.0 + (receiveTime.tv_usec - g_data.sendTime.tv_usec) / 1000.0;

	/* Update time statistics */
	if (g_data.roundTripTime[TX_COUNT_TO_SEQ_NUM(g_data.txCount)] < g_data.roundTripMinTimeMs || g_data.rxCount == 0)
		g_data.roundTripMinTimeMs = g_data.roundTripTime[TX_COUNT_TO_SEQ_NUM(g_data.txCount)];
	if (g_data.roundTripTime[TX_COUNT_TO_SEQ_NUM(g_data.txCount)] > g_data.roundTripMaxTimeMs)
		g_data.roundTripMaxTimeMs = g_data.roundTripTime[TX_COUNT_TO_SEQ_NUM(g_data.txCount)];
	g_data.roundTripCumulatedTimeMs += g_data.roundTripTime[TX_COUNT_TO_SEQ_NUM(g_data.txCount)];

	g_data.rxCount++;

	/* Update the std deviation */
	if (g_data.rxCount > 1)
	{
		double sum = 0.0;
		double averageTimeMs = g_data.roundTripCumulatedTimeMs / g_data.rxCount;
		for (uint32_t i = 0; i < g_data.rxCount; i++)
		{
			/* Add the square of the difference between the time and the average */
			sum += pow(g_data.roundTripTime[i] - averageTimeMs, 2);
		}
		g_data.stdDevTimeMs = sqrt(sum / g_data.rxCount);
	}
	else
		g_data.stdDevTimeMs = 0;
}

static uint8_t FT_ReceiveICMPReply(int sockfd, struct sockaddr_in *destAddr)
{
	uint8_t status = STATUS_OK;

	uint8_t recvPkt[MAX_ETH_FRAME_LEN];
	socklen_t addrLen = sizeof(*destAddr);

	/* Receive the ICMP ECHO_REPLY packet */
	g_data.replyBytes = recvfrom(sockfd, recvPkt, sizeof(recvPkt), 0, (struct sockaddr *)destAddr, &addrLen);

	if (g_data.replyBytes < (uint32_t)(g_data.ipHeaderBytes + g_data.icmpHeaderBytes + g_data.dataBytes))
		status = STATUS_ERROR;
	else
	{
		/* Extract IP header */
		struct iphdr *ipPkt = (struct iphdr *)recvPkt;

		/* Read the IP header data's */
		uint8_t ipHeaderLen = ipPkt->ihl * 4; // IP header length is in words (4 bytes multiples)
		g_data.RxTtl = ipPkt->ttl;

		/* Extract the ICMP header from received packet at the ICMP Header offset */
		struct icmphdr *icmpHdr = (struct icmphdr *)(recvPkt + ipHeaderLen);

		/* Check if the received packet is an ICMP ECHO_REPLY packet */
		if ((icmpHdr->type != ICMP_ECHOREPLY) || (icmpHdr->un.echo.id != g_data.pid))
		{
			if (icmpHdr->type == ICMP_DEST_UNREACH)
			{
				status = STATUS_UNREACHABLE;
				FT_PrintICMPDetails(recvPkt, destAddr);
			}
			else
				status = STATUS_ERROR;
		}

		if (status == STATUS_OK)
		{
			/* Check if the received packet is a duplicated packet */
			if (icmpHdr->un.echo.sequence < TX_COUNT_TO_SEQ_NUM(g_data.txCount))
				g_data.isDuplicated = true;

			/* Update the statistics */
			FT_UpdateStats();
		}
	}

	return (status);
}

static uint16_t FT_Checksum(void *Pkt, int bytesLen)
{
	uint16_t *buffer = Pkt;

	/* Sum all 16-bit words of the packet */
	uint32_t sum16Bits = 0;
	for (sum16Bits = 0; bytesLen > 1; bytesLen -= 2)
		sum16Bits += *buffer++;

	/* Add left-over byte, if any */
	if (bytesLen == 1)
		sum16Bits += *((uint8_t *)buffer);

	/* Add 16-bit MSB overflow to LSB 16-bits */
	while (sum16Bits >> OFFSET_16_BITS)
		sum16Bits = (sum16Bits >> OFFSET_16_BITS) + (sum16Bits & MASK_16_BITS);

	/* One's complement */
	uint16_t result = ~sum16Bits;

	return (result);
}
