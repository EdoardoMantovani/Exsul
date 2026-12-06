int pci_enable_msix_range(struct pci_dev *dev, struct msix_entry *entries, int minvec, int maxvec){
	int ret = 0;

	#ifdef EXSUL_PCI_SUPPORT
	ret = __pci_enable_msix_range(dev, entries, minvec, maxvec, NULL, 0);
	#endif
	return ret;
}
