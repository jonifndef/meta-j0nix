#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>

struct vndev {
    struct net_device *net_dev;
    struct napi_struct *napi;
};

static struct vndev *priv;

static int vndev_open(struct net_device *dev)
{
	netif_start_queue(dev);
	pr_info("vndev: interface opened\n");
	return 0;
}

static int vndev_stop(struct net_device *dev)
{
	netif_stop_queue(dev);
	pr_info("vndev: interface closed\n");
	return 0;
}

static netdev_tx_t vndev_xmit(struct sk_buff *skb, struct net_device *dev)
{
    pr_info_ratelimited("vndev: TX packet of %u bytes\n", skb->len);

	dev->stats.tx_packets++;
	dev->stats.tx_bytes += skb->len;

	/* Free the socket buffer since there is no real hardware */
	dev_kfree_skb(skb);

	return NETDEV_TX_OK;
}

static const struct net_device_ops vndev_netdev_ops = {
	.ndo_open       = vndev_open,
	.ndo_stop       = vndev_stop,
	.ndo_start_xmit = vndev_xmit,
};

static int __init virtual_netdev_init(void)
{
	pr_info("Vndev init\n");

    // this can be changed to something like devm_alloc_etherdev in a probed driver
    struct net_device *net_dev = alloc_etherdev(sizeof(struct vndev));
    if (!net_dev) {
	    //pr_info("Vndev exit");
        return -ENOMEM;
    }

    eth_hw_addr_random(net_dev);
    net_dev->netdev_ops = &vndev_netdev_ops;

    priv = netdev_priv(net_dev);
    priv->net_dev = net_dev;

    int ret = register_netdev(net_dev);
    if (ret) {
        free_netdev(net_dev);
        return ret;
    }

	pr_info("Vndev init suceeded\n");

	return 0;
}

static void __exit virtual_netdev_exit(void)
{
	pr_info("Vndev exit");

    unregister_netdev(priv->net_dev);
    free_netdev(priv->net_dev);
}

module_init(virtual_netdev_init);
module_exit(virtual_netdev_exit);
MODULE_LICENSE("GPL");
