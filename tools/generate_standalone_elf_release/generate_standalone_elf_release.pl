#!/usr/bin/perl

# Made by Edoardo Mantovani, 2026
# Simple tool which permits to generate the standalone ELF releases for different USB drivers
# works on Linux only (for obvious reasons)

use strict;

my $ls = undef;
my $find = undef;
my $zstd = undef;
my $find_result = undef;
my $kernel_lib  = undef;
my $module_name = undef;
my $kernel_version = undef;
my $kernel_version_tmp = undef;

my $exsul_binary_path = undef;
my @exsul_lkm_list = (
	# bluetooth drivers
	"btintel.ko", "btrtl.ko", "btqca.ko", "btusb.ko",
	# realtek Wi-Fi drivers
	"rtw89_core", "rtw89_usb", "rtw89_8851b.ko", "rtw89_8851bu.ko", "rtw89_8852b.ko", "rtw89_8852bu.ko", "rtw89_8852c.ko", "rtw89_8852cu.ko", "rtw89_8922a.ko", "rtw89_8922au.ko");

my $exsul_path = shift || die "[!] give a valid exsul path!\n";
$exsul_binary_path = $exsul_path . "./bin/exsul";

if(!(-e $exsul_binary_path)){
	die("[!] the Exsul executable doesn\'t exists!\n");
}

$kernel_lib = "/lib/modules/";
# detect Linux utils
$ls = `which ls`;
chomp($ls);
$find = `which find`;
chomp($find);
$zstd = `which zstd`;
chomp($zstd);

foreach(`$ls $kernel_lib`){
	$kernel_version_tmp = $_;
	chomp($kernel_version_tmp);
	$kernel_version = ((split("/", $kernel_version_tmp))[-1]);
	foreach(@exsul_lkm_list){
		$module_name = $_;
		chomp($module_name);
		# use '$module_name*' because in many distros zstd is used for compressing kernel drivers
		$find_result = `$find $kernel_lib$kernel_version_tmp -type f -name $module_name*`;
		chomp($find_result);
		if($find_result){
			print("[*] found $find_result for linux kernel $kernel_version\n");
			# detect if the modules are compressed with zstd, in case, decompress them and then pass to exsul
			if($find_result =~ "zst"){
				# use zstd here.
			}
		}
	}
}
