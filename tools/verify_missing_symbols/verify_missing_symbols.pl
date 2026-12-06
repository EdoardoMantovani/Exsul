#!/usr/bin/perl

# Made by Edoardo Mantovani, 2026
# Simple tool written for understanding which functions still needs to be implemented in Exsul,

use strict;
no warnings;

print("example usage: verify_missing_symbols.pl btintel.ko exsul_path\n");
my $target_kernel_object = shift || die "[!] please provide a kernel object name!\n";
my $exsul_path = shift || die "[!] please provide the exsul path!\n";
my $grep = undef;
my $readelf = undef;
my $symbol = undef;
my $und_symbol = undef;
my $exsul_verify_func = undef;
my $exsul_stubs_functions = undef;
my $exsul_stubs_variables = undef;

$grep = `which grep`;
chomp($grep);
if(!$grep){
	die("[!] grep not found on the target system!\n");
}
$readelf = `which readelf`;
chomp($readelf);
if(!$readelf){
	die("[!] readelf not found on the target system!\n");
}

$exsul_stubs_functions = $exsul_path . "/stubs/functions/";
$exsul_stubs_variables = $exsul_path . "/stubs/variables/";
foreach(`$readelf -sW $target_kernel_object | $grep -i UND`){
	$symbol = $_;
	chomp($symbol);
	$und_symbol = (split / /, $symbol)[-1];
	if(!($und_symbol eq "UND")){
		$exsul_verify_func = "$exsul_stubs_functions$und_symbol.c";
		if(!(-e $exsul_verify_func)){
			# verify also with the variable stubs folder before printing the output
			$exsul_verify_func = "$exsul_stubs_variables$und_symbol.c";
			if(!(-e $exsul_verify_func)){
				print("[!] stub $und_symbol not implemented!\n");
			}
		}
	}
}
