/* A command-line utility for calculating net price and tax value based on gross price and tax rate 
 * Written by dev-dmitrii-g */ 

#include <getopt.h>
#include <unistd.h>
#include <iostream>

#define PROGRAM_NAME "ntp"
#define VERSION "1.0"
#define AUTHOR "dev-dmitrii-g"

using std::cout, std::cin, std::endl;

/* Displays intended program usage */
void help()
{
	cout << "Usage: "<< PROGRAM_NAME << " [OPTION]..." << endl;
	cout << "A command-line utility for calculating net price and tax value based on gross price and tax rate" << endl;
	cout << "  -h, --help\t\tdisplay this help and exit" << endl;
	cout << "  -v, --version\t\toutput version information and exit" << endl;
}

/* Displays intended program usage */
void version()
{
	cout << PROGRAM_NAME << " " << VERSION << endl;
	cout << "Written by " << AUTHOR << "." << endl;
}

/* Calculate net price
 * @param gross price, tax rate, and a reference to net price */
void cnp(float gp, float tr, float& np)
{
	np = gp / (1 + tr / 100);
}

/* Calculate tax value
 * @param gross price, net price, and a reference to tax value */
void ctv(float gp, float np, float& tv)
{
	tv = gp - np;
}

int main(int argc, char* argv[])
{
	int opt;
	int option_index = 0;

	static struct option long_options[] = {
		{"help",	no_argument,	0,	'h'},
		{"version",	no_argument,	0,	'v'},
		{0,			0,				0,	0}
	};

	while ((opt = getopt_long(argc, argv, "hv", long_options, &option_index)) != -1)
	{
		switch(opt)
		{
			case 'h': help(); return 0;
			case 'v': version(); return 0;
		}
	}
	// Declare gross price, tax rate, net price, and tax value
	float gp, tr, np, tv;

	// Take an input from the user
	cout << "Enter a gross price: "; cin >> gp;
	cout << "Enter a tax rate: "; cin >> tr;
	 
	// Calculate and pass output back to the user
	cnp(gp, tr, np); cout << "Net price: " << np << endl;
	ctv(gp, np, tv); cout << "Tax value: " << tv << endl;
	
	return 0;
}
