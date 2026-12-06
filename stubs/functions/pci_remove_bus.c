void pci_remove_bus(struct pci_bus *bus){
	struct pci_ops *pci_ops = NULL;
	void (*remove_bus)(struct pci_bus *bus) = NULL;

	list_del(&bus->node);
	pci_ops = bus->ops;
	if(pci_ops != NULL){
		remove_bus = pci_ops->remove_bus;
		if (remove_bus != NULL){
			remove_bus(bus);
		}
	}
}
