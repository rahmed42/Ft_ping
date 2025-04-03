/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/04 17:50:00 by rahmed            #+#    #+#             */
/*   Updated: 2025/02/02 23:56:47 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/* Includes */
/* ************************************************************************** */
#include "ft_ping.h"

#include <signal.h> // signal
#include <locale.h> // setlocale

/* ************************************************************************** */
/* Globals Init */
/* ************************************************************************** */
t_Data g_data = {0};

/* ************************************************************************** */
/* Private functions Prototypes */
/* ************************************************************************** */
static void FT_HandleSigInt(int signum);
static void FT_HandleSigQuit(int signum);

/* ************************************************************************** */
/* Public functions */
/* ************************************************************************** */
int main(int argc, char **argv)
{
	/* Check if the host operand is missing */
	if ((argc < 2) || (strcmp(argv[1], "--") == 0))
	{
		FT_ArgMissingHostOperand();
		return (1);
	}
	else
	{
		/* Init default values */
		uint8_t argCount = 1;
		g_data.pid = getpid();
		g_data.jobId++;
		g_data.icmpHeaderBytes = sizeof(struct icmphdr);
		g_data.ipHeaderBytes = 20U;

		/* Configure default values */
		g_data.interval = INTERVAL_TIME;
		g_data.dataBytes = DEFAULT_DATA_SIZE;
		g_data.TxTtl = TTL_VALUE;
		g_data.tos = TOS_VALUE;
		g_data.wait.tv_sec = TIMEOUT_VALUE_SEC;
		g_data.wait.tv_usec = TIMEOUT_VALUE_USEC;

		/* Handle SIGINT and SIGQUIT signals */
		signal(SIGINT, FT_HandleSigInt);
		signal(SIGQUIT, FT_HandleSigQuit);

		/* Set the locale to French to have the comma decimal separator */
		setlocale(LC_NUMERIC, "fr_FR.UTF-8");

		while (argCount < argc)
		{
			if (FT_ArgProcessing(argc, argv, &argCount) != STATUS_OK)
				return (1);
		}

		return (0);
	}
}

/* ************************************************************************** */
/* Private functions */
/* ************************************************************************** */
/* Handle SIGINT (CTRL C) */
static void FT_HandleSigInt(int signum)
{
	(void)signum;
	FT_PrintStatistics();
	FT_FreeAllocated();
	exit(0);
}

/* Handle SIGQUIT (CTRL \) */
static void FT_HandleSigQuit(int signum)
{
	(void)signum;
	printf("[%u]    %d quit       ping %s\n", g_data.jobId, g_data.pid, g_data.host);
	FT_FreeAllocated();
	exit(0);
}
