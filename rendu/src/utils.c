/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rahmed <rahmed@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/12 11:24:06 by rahmed            #+#    #+#             */
/*   Updated: 2025/03/23 18:32:12 by rahmed           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/* Includes */
/* ************************************************************************** */
#include "ft_ping.h"

/* ************************************************************************** */
/* Private functions Prototypes */
/* ************************************************************************** */
static uint8_t FT_HostManagement(int argc, char **argv, uint8_t *argCount);
static void FT_ResetStatistics(void);
static uint8_t FT_ArgChecker(int argc, char **argv, uint8_t *argCount, uint8_t *argValPos);
static void FT_ArgMissingOptionArgument(char *arg);
static void FT_ArgUnrecognizedOption(char *arg);
static void FT_ArgInvalidOption(char *arg);
static void FT_PrintVersion(void);
static void FT_ArgInvalidvalue(char *arg, uint8_t argValPos);
static void FT_PrintHelperInfo(void);
static void FT_PrintHelp(void);
static void FT_PrintUsage(void);
#ifdef BONUS
static bool FT_ManageArgValue(void *dataValue, int argc, char **argv, uint8_t *argCount, uint8_t *currValPos, uint8_t *argType);
#endif

/* ************************************************************************** */
/* Public functions */
/* ************************************************************************** */
void FT_FreeAllocated(void)
{
	if (g_data.host != NULL)
	{
		free(g_data.host);
		g_data.host = NULL;
	}
}

uint8_t FT_ArgProcessing(int argc, char **argv, uint8_t *argCount)
{
	int status = STATUS_OK;
	static uint8_t argValPos = 0;

	switch (FT_ArgChecker(argc, argv, argCount, &argValPos))
	{
		/* Mandatory cases */
	case HOST:
		status = FT_HostManagement(argc, argv, argCount);
		break;

	case ARG_HELP:
		FT_PrintHelp();
		status = STATUS_END;
		break;

	case ARG_USAGE:
		FT_PrintUsage();
		status = STATUS_END;
		break;

	case ARG_VERSION:
		FT_PrintVersion();
		status = STATUS_END;
		break;

		/* Bonus cases */
#ifdef BONUS
	case ARG_COUNT:
	case ARG_INTERVAL:
	case ARG_DATA_BYTES:
	case ARG_TOS:
	case ARG_TTL:
	case ARG_WAIT:
	case ARG_TIMEOUT:
		if (argv[*argCount + 1] == NULL)
		{
			FT_ArgMissingHostOperand();
			status = STATUS_ERROR;
		}
		else
			(*argCount)++;
		break;

	case ARG_VALUE_OUT_OF_BOUNDS:
		status = STATUS_ERROR;
		break;
#endif

		/* Corner cases */
	case ARG_NO_ACTION:
		break;

	case ARG_MISSING_OPT_ARG:
		FT_ArgMissingOptionArgument(&argv[*argCount][argValPos]);
		status = STATUS_ERROR;
		break;

	case ARG_MISSING_HOST_OPERAND:
		FT_ArgMissingHostOperand();
		status = STATUS_ERROR;
		break;

	case ARG_INVALID_OPTION:
		FT_ArgInvalidOption(&argv[*argCount][argValPos]);
		status = STATUS_ERROR;
		break;

	case ARG_INVALID_VALUE:
		status = STATUS_ERROR;
		break;

	case ARG_ERROR:
	default:
		FT_ArgUnrecognizedOption(argv[*argCount]);
		status = STATUS_ERROR;
		break;
	}
	return (status);
}

void FT_PrintStatistics(void)
{
	printf("--- %s ping statistics ---\n", g_data.host);
	printf("%u packets transmitted, %u packets received, %u%% packet loss\n",
		   g_data.txCount, g_data.rxCount, (g_data.txCount - g_data.rxCount) * 100 / g_data.txCount);
	if (g_data.rxCount == 0)
		g_data.roundTripAvgTimeMs = 0;
	else
		g_data.roundTripAvgTimeMs = g_data.roundTripCumulatedTimeMs / g_data.rxCount;

	if (g_data.rxCount != 0)
		printf("round-trip min/avg/max/stddev = %.3f/%.3f/%.3f/%.3f ms\n",
			   g_data.roundTripMinTimeMs,
			   g_data.roundTripAvgTimeMs,
			   g_data.roundTripMaxTimeMs,
			   g_data.stdDevTimeMs);
}

void FT_ArgMissingHostOperand(void)
{
	printf("ft_ping: missing host operand\n");
	FT_PrintHelperInfo();
}

/* ************************************************************************** */
/* Private functions */
/* ************************************************************************** */

static uint8_t FT_HostManagement(int argc, char **argv, uint8_t *argCount)
{
	int status = STATUS_OK;

	/* Free the allocated memory */
	FT_FreeAllocated();

	g_data.host = malloc(strlen(argv[*argCount]) + 1);
	if (g_data.host == NULL)
		status = STATUS_ERROR;
	else
	{
		strncpy(g_data.host, argv[*argCount], strlen(argv[*argCount]) + 1);
		g_data.host[strlen(argv[*argCount])] = '\0';

		int i = 0;
		gettimeofday(&g_data.startTime, NULL);

		while ((i < g_data.count) || (g_data.count == 0))
		{
			g_data.txCount++;

			if (ft_ping() == STATUS_END)
			{
				FT_FreeAllocated();
				return (STATUS_END);
			}

			/* Check the timeout if there is one defined */
			if (g_data.timeout.tv_sec != 0)
			{
				struct timeval currentTime;
				gettimeofday(&currentTime, NULL);
				if ((currentTime.tv_sec - g_data.startTime.tv_sec) >= g_data.timeout.tv_sec)
					break;
			}

			sleep(g_data.interval);
			if (g_data.count != 0)
				i++;
		}

		FT_PrintStatistics();
		FT_ResetStatistics();
		FT_FreeAllocated();

		if (*argCount + 1 < argc)
			(*argCount)++;
		else
			status = STATUS_END;
	}

	return (status);
}

static void FT_ResetStatistics(void)
{
	g_data.rxCount = 0;
	g_data.txCount = 0;
	g_data.roundTripMinTimeMs = 0;
	g_data.roundTripMaxTimeMs = 0;
	g_data.roundTripAvgTimeMs = 0;
	g_data.roundTripCumulatedTimeMs = 0;
	g_data.stdDevTimeMs = 0;
	g_data.isDuplicated = false;
}

static uint8_t FT_ArgChecker(int argc, char **argv, uint8_t *argCount, uint8_t *argValPos)
{
	/* Unrecognized option */
	uint8_t argType = ARG_ERROR;

	/* Check if there is an option '-' */
	if (argv[*argCount][0] == '-')
	{
		/* Check if its a long '--' option */
		if (argv[*argCount][1] == '-')
		{
			if (strcmp(argv[*argCount], "--verbose") == 0)
			{
				g_data.isVerbose = true;
				if ((*argCount) + 1 < argc)
				{
					(*argCount)++;
					argType = ARG_NO_ACTION;
				}
				else
					argType = ARG_MISSING_HOST_OPERAND;
			}
			else if (strcmp(argv[*argCount], "--usage") == 0)
				argType = ARG_USAGE;
			else if (strcmp(argv[*argCount], "--help") == 0)
				argType = ARG_HELP;
			else if (strcmp(argv[*argCount], "--version") == 0)
				argType = ARG_VERSION;
#ifdef BONUS
			/* Stop after sending NUMBER packets */
			else if (strncmp(argv[*argCount], "--count=", 8) == 0)
			{
				argType = ARG_COUNT;
				g_data.count = atoi(&argv[*argCount][8]);
			}
			/* Wait NUMBER seconds between sending each packet */
			else if (strncmp(argv[*argCount], "--interval=", 11) == 0)
			{
				argType = ARG_INTERVAL;
				g_data.interval = atoi(&argv[*argCount][11]);
				if (g_data.interval <= 0)
				{
					printf("ft_ping: option value too small: %d\n", g_data.interval);
					argType = ARG_VALUE_OUT_OF_BOUNDS;
				}
			}
			/* Send NUMBER data octets */
			else if (strncmp(argv[*argCount], "--size=", 7) == 0)
			{
				argType = ARG_DATA_BYTES;
				g_data.dataBytes = atoi(&argv[*argCount][7]);
			}
			/* Set type of service (TOS) to NUM */
			else if (strncmp(argv[*argCount], "--tos=", 6) == 0)
			{
				argType = ARG_TOS;
				g_data.tos = atoi(&argv[*argCount][6]);
			}
			/* Specify N as time-to-live */
			else if (strncmp(argv[*argCount], "--ttl=", 6) == 0)
			{
				argType = ARG_TTL;
				g_data.TxTtl = atoi(&argv[*argCount][6]);
			}
			/* Number of seconds to wait for response */
			else if (strncmp(argv[*argCount], "--linger=", 9) == 0)
			{
				argType = ARG_WAIT;
				g_data.wait.tv_sec = atoi(&argv[*argCount][9]);
			}
			/* Stop after N seconds */
			else if (strncmp(argv[*argCount], "--timeout=", 10) == 0)
			{
				argType = ARG_TIMEOUT;
				g_data.timeout.tv_sec = atoi(&argv[*argCount][10]);
			}
			/* Quiet output */
			else if (strcmp(argv[*argCount], "--quiet") == 0)
			{
				g_data.quiet = true;
				(*argCount)++;
				argType = ARG_NO_ACTION;
			}
#endif
			else if (strcmp(argv[*argCount], "--") == 0)
			{
				(*argCount)++;
				argType = ARG_NO_ACTION;
			}
		}
		/* Its a short '-' option */
		else
		{
			bool isEndOfArg = false;
			for (uint8_t currValPos = 1; argv[*argCount][currValPos] != '\0' && !isEndOfArg; currValPos++)
			{
				switch (argv[*argCount][currValPos])
				{
				/* Verbose */
				case 'v':
					g_data.isVerbose = true;
					if (argv[*argCount][currValPos + 1] == '\0')
					{
						if ((*argCount) + 1 < argc)
						{
							argType = ARG_NO_ACTION;
							(*argCount)++;
						}
						else
							argType = ARG_MISSING_HOST_OPERAND;
						isEndOfArg = true;
					}
					else
						argType = ARG_NO_ACTION;
					break;
					/* Help */
				case '?':
					argType = ARG_HELP;
					isEndOfArg = true;
					break;
					/* Version */
				case 'V':
					argType = ARG_VERSION;
					isEndOfArg = true;
					break;
#ifdef BONUS
				/* Stop after sending NUMBER packets */
				case 'c':
					argType = ARG_COUNT;
					isEndOfArg = FT_ManageArgValue(&g_data.count, argc, argv, argCount, &currValPos, &argType);
					break;
				/* Wait NUMBER seconds between sending each packet */
				case 'i':
					argType = ARG_INTERVAL;
					isEndOfArg = FT_ManageArgValue(&g_data.interval, argc, argv, argCount, &currValPos, &argType);
					if (g_data.interval <= 0)
					{
						printf("ft_ping: option value too small: %d\n", g_data.interval);
						argType = ARG_VALUE_OUT_OF_BOUNDS;
					}
					break;
				/* Send NUMBER data octets */
				case 's':
					argType = ARG_DATA_BYTES;
					isEndOfArg = FT_ManageArgValue(&g_data.dataBytes, argc, argv, argCount, &currValPos, &argType);
					break;
				/* Set type of service (TOS) to NUM */
				case 'T':
					argType = ARG_TOS;
					isEndOfArg = FT_ManageArgValue(&g_data.tos, argc, argv, argCount, &currValPos, &argType);
					break;
				/* Number of seconds to wait for response */
				case 'W':
					argType = ARG_WAIT;
					isEndOfArg = FT_ManageArgValue(&g_data.wait.tv_sec, argc, argv, argCount, &currValPos, &argType);
					break;
				/* Stop after N seconds */
				case 'w':
					argType = ARG_TIMEOUT;
					isEndOfArg = FT_ManageArgValue(&g_data.timeout.tv_sec, argc, argv, argCount, &currValPos, &argType);
					break;
				/* Quiet output */
				case 'q':
					g_data.quiet = true;
					if (argv[*argCount][currValPos + 1] == '\0')
					{
						(*argCount)++;
						isEndOfArg = true;
					}
					argType = ARG_NO_ACTION;
					break;
#endif
				default:
					argType = ARG_INVALID_OPTION;
					isEndOfArg = true;
					break;
				}
				*argValPos = currValPos;
			}
		}
	}
	/* No more option get the host */
	else
		argType = HOST;

	/* Check if there is a missing host operand */
	if (*argCount >= argc && argType == HOST)
		argType = ARG_MISSING_HOST_OPERAND;

	return (argType);
}

#ifdef BONUS
static bool FT_ManageArgValue(void *dataValue, int argc, char **argv, uint8_t *argCount, uint8_t *currValPos, uint8_t *argType)
{
	bool isEndOfArg = false;

	/* Stacked value to the arg -xVAL*/
	if (argv[*argCount][*currValPos + 1] != '\0')
	{
		*(int *)dataValue = atoi(&argv[*argCount][*currValPos + 1]);

		uint8_t currValPosCheck = *currValPos;
		/* Go to the end of the value */
		while (isdigit(argv[*argCount][currValPosCheck + 1]))
			currValPosCheck++;

		/* Invalid value */
		if (argv[*argCount][currValPosCheck + 1] != '\0')
		{
			isEndOfArg = true;
			FT_ArgInvalidvalue(&argv[*argCount][*currValPos + 1], currValPosCheck - 1);
			*argType = ARG_INVALID_VALUE;
		}
		else
		{
			*currValPos = currValPosCheck;
		}
	}
	/* Value in the next arg -x VAL */
	else if ((*argCount + 1 < argc))
	{
		(*argCount)++;
		isEndOfArg = true;

		*(int *)dataValue = atoi(argv[*argCount]);

		/* Go to the end of the value */
		*currValPos = 0;
		while (isdigit(argv[*argCount][*currValPos]))
			(*currValPos)++;

		/* Invalid value */
		if (argv[*argCount][*currValPos] != '\0')
		{
			FT_ArgInvalidvalue(argv[*argCount], *currValPos);
			*argType = ARG_INVALID_VALUE;
		}
	}
	/* Missing value */
	else
		*argType = ARG_MISSING_OPT_ARG;

	return (isEndOfArg);
}
#endif

static void FT_ArgMissingOptionArgument(char *arg)
{
	printf("ft_ping: option requires an argument -- '%c'\n", arg[0]);
	FT_PrintHelperInfo();
}

static void FT_ArgUnrecognizedOption(char *arg)
{
	printf("ft_ping: unrecognized option '%s'\n", arg);
	FT_PrintHelperInfo();
}

static void FT_ArgInvalidOption(char *arg)
{
	printf("ft_ping: invalid option -- '%s'\n", arg);
	FT_PrintHelperInfo();
}

static void FT_ArgInvalidvalue(char *arg, uint8_t argValPos)
{
	/* Set the value position and print it's arg */
	printf("ft_ping: invalid value (`%s' near `%s')\n", arg, &arg[argValPos]);
}

static void FT_PrintHelperInfo(void)
{
	printf("Try 'ft_ping --help' or 'ft_ping --usage' for more information.\n");
}

static void FT_PrintHelp(void)
{
	printf("Usage: ft_ping [OPTION...] HOST ...\n");
	printf("Send ICMP ECHO_REQUEST packets to network hosts.\n\n");

	printf(
#ifdef BONUS
	// " Options controlling ICMP request types:\n"
	/* "      --address              send ICMP_ADDRESS packets (root only)\n" */
	/* "      --echo                 send ICMP_ECHO packets (default)\n" */
	/* "      --mask                 same as --address\n" */
	/* "      --timestamp            send ICMP_TIMESTAMP packets\n" */
	/* " -t, --type=TYPE            send TYPE packets (root only)\n" */
#endif
		" \nOptions valid for all request types:\n\n"
#ifdef BONUS
		"  -c, --count=NUMBER         stop after sending NUMBER packets\n"
		/* "  -d, --debug                set the SO_DEBUG option\n" */
		"  -i, --interval=NUMBER      wait NUMBER seconds between sending each packet\n"
		/* "  -n, --numeric              do not resolve host addresses\n" */
		/* "  -r, --ignore-routing       send directly to a host on an attached network\n" */
		"      --ttl=N                specify N as time-to-live\n"
		"  -T, --tos=NUM              set type of service (TOS) to NUM\n"
#endif
		"  -v, --verbose              verbose output\n"
#ifdef BONUS
		"  -w, --timeout=N            stop after N seconds\n"
		"  -W, --linger=N             number of seconds to wait for response\n"
#endif
		" \nOptions valid for --echo requests:\n\n"
#ifdef BONUS
		/* "  -f, --flood                flood ping (root only)\n" */
		/* "      --ip-timestamp=FLAG    IP timestamp of type FLAG, which is one of\n" */
		/* "                             \"tsonly\" and \"tsaddr\"\n" */
		/* "  -l, --preload=NUMBER       send NUMBER packets as fast as possible before\n" */
		/* "                             falling into normal mode of behavior (root only)\n" */
		/* "  -p, --pattern=PATTERN      fill ICMP packet with given pattern (hex)\n" */
		"  -q, --quiet                quiet output\n"
		/* "  -R, --route                record route\n" */
		"  -s, --size=NUMBER          send NUMBER data octets\n\n"
#endif
		"  -?, --help                 give this help list\n"
		"      --usage                give a short usage message\n"
		"  -V, --version              print program version\n"

		"\nMandatory or optional arguments to long options are also mandatory or optional\n"
		"for any corresponding short options.\n"

		"\nOptions marked with (root only) are available only to superuser.\n"

		"\nReport bugs to <rahmed@student.42.fr>.\n");
}

static void FT_PrintUsage(void)
{
	printf("Usage: ft_ping [-v"
#ifdef BONUS
		   "q"
#endif
		   "?V]"
#ifdef BONUS
		   " [-c NUMBER] [-i NUMBER] [-s NUMBER] [-T NUM] [-w N] [-W N]\n"
		   "               [--count=NUMBER] [--interval=NUMBER] [--size=NUMBER]\n"
		   "               [--quiet] [--tos=NUM] [--timeout=N] [--linger=N]\n"
#endif
		   "               [--verbose] [--help] [--usage] [--version]\n"
		   "               HOST ...\n");
}

static void FT_PrintVersion(void)
{
	printf(
		"ft_ping (42 Nice) 1.0\n"
		"Copyright (C) 2025 Free Software Foundation, Inc.\n"
		"Open source software for 42Nice school project.\n"
		"This is free software: you are free to change and redistribute it.\n"
		"There is NO WARRANTY, to the extent permitted by law.\n"

		"\nWritten by Rabah AHMED (rahmed).\n");
}
