/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_ping.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/04 17:44:26 by rahmed            #+#    #+#             */
/*   Updated: 2025/02/02 20:53:23 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PING_H
#define FT_PING_H

/* ************************************************************************** */
/* Includes */
/* ************************************************************************** */
#include <stdio.h>
#include <stdint.h>	   // uint8_t
#include <string.h>	   // strcmp
#include <stdlib.h>	   // atoi
#include <stdbool.h>   // bool
#include <unistd.h>	   // sleep, getpid
#include <sys/types.h> // pid_t
#include <ctype.h>	   // isdigit

#include <sys/time.h> // timeval

#include <netinet/ip_icmp.h> // icmp
#include <netinet/ip.h>		 // iphdr

/* ************************************************************************** */
/* Structures and Defines */
/* ************************************************************************** */

/* DEFAULT VALUES */
/* Time interval for PING in second */
#define INTERVAL_TIME (1U)

/* TOS Value for PING */
#define TOS_VALUE (0U)

/* TTL Value for PING */
#define TTL_VALUE (64U)

/* Timeout for PING */
#define TIMEOUT_VALUE_SEC (1U)
#define TIMEOUT_VALUE_USEC (0U)

/* MAGIC NUMBERS */
/* MAX ETHERNET FRAME LEN */
#define MAX_ETH_FRAME_LEN (1518U)
#define DEFAULT_DATA_SIZE (56U)

/* SEQUENCE Number conversion */
#define TX_COUNT_TO_SEQ_NUM(x) (x - 1U)

/* Masks */
#define MASK_16_BITS (0xFFFF)
#define MASK_3BITS_MSB_UINT16 (0xE000)
#define MASK_13BITS_LSB_UINT16 (0x1FFF)

/* Offset */
#define OFFSET_16_BITS (16U)
#define OFFSET_13_BITS (13U)


/* ENUMS */
/* Args */
enum
{
	HOST = 0,
	ARG_NO_ACTION,
	ARG_ERROR,
	ARG_INVALID_OPTION,
	ARG_INVALID_VALUE,
	ARG_VALUE_OUT_OF_BOUNDS,
	ARG_MISSING_OPT_ARG,
	ARG_MISSING_HOST_OPERAND,
	ARG_HELP,
	ARG_USAGE,
	ARG_VERSION,
	ARG_COUNT,
	ARG_INTERVAL,
	ARG_DATA_BYTES,
	ARG_TOS,
	ARG_TTL,
	ARG_WAIT,
	ARG_TIMEOUT,
};

/* Status */
enum
{
	STATUS_OK = 0,
	STATUS_END,
	STATUS_ERROR,
	STATUS_UNREACHABLE
};

/* STRUCTURES */
typedef struct s_Data
{
	/* Configurable values */
	int count;				/* Number of packets to send */
	int interval;			/* Time interval in seconds */
	int dataBytes;			/* Payload Size */
	int tos;				/* Type of Service */
	int TxTtl;				/* Sent Time to Live */
	int RxTtl;				/* Received Time to Live */
	struct timeval wait;	/* Receive wait value */
	struct timeval timeout; /* Timeout value */
	bool quiet;				/* Quiet mode */

	struct timeval startTime; /* Start time of the first packet */

	pid_t pid;		/* Process ID */
	uint32_t jobId; /* Job ID */

	char *host; /* Host name or IP address */

	uint8_t ipHeaderBytes;	 /* IP header size = 20 bytes */
	uint8_t icmpHeaderBytes; /* ICMP header size = 8 bytes */
	uint32_t replyBytes;

	uint32_t rxCount; /* Number of packets received */
	uint32_t txCount; /* Number of packets sent */

	double roundTripMinTimeMs;		 /* Round trip min time in ms */
	double roundTripMaxTimeMs;		 /* Round trip max time in ms */
	double roundTripCumulatedTimeMs; /* Round trip cumulated time in ms */
	double roundTripAvgTimeMs;		 /* Round trip average time in ms */
	double stdDevTimeMs;			 /* Round trip standard deviation in ms */
	double roundTripTime[1000];		 /* Round trip time in ms */

	bool isDuplicated;		 /* Check if the packet is duplicated */
	struct timeval sendTime; /* Time of sending the packet */

	bool isVerbose; /* Verbose mode */

} t_Data;

/* ************************************************************************** */
/* Globals */
/* ************************************************************************** */
extern t_Data g_data;

/* ************************************************************************** */
/* Public functions Prototypes */
/* ************************************************************************** */
/* ping.c */
uint8_t ft_ping(void);

/* utils.c */
void FT_FreeAllocated(void);
uint8_t FT_ArgProcessing(int argc, char **arg, uint8_t *argCount);
void FT_PrintStatistics(void);
void FT_ArgMissingHostOperand(void);

#endif