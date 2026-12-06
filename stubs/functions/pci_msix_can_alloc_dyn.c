bool pci_msix_can_alloc_dyn(struct pci_dev *pci_dev){
	#ifdef EXSUL_PCI_SUPPORT
	if (pci_dev->msix_cap == 0){
		return false;
	}
	return pci_msi_domain_supports(pci_dev, MSI_FLAG_PCI_MSIX_ALLOC_DYN, DENY_LEGACY);
	#else
	return false;
	#endif
}
