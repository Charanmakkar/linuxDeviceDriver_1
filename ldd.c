#include<linux/init.h>
#include<linux/module.h>
#include<linux/proc_fs.h>


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Charanpreet Singh");
MODULE_DESCRIPTION("Sample Code");

static struct proc_dir_entry *custom_proc_node;

// Added __user macro to p_userSpaceBuffer to satisfy kernel safety checks
static ssize_t Charan_read(struct file * p_filePointer, char __user * p_userSpaceBuffer, size_t count, loff_t * offSet)
{
    char responseToTerminal[]="Ack!!\n";
    size_t len = strlen(responseToTerminal);
    ssize_t return_val = 0; // 1. Define a single return variable

    printk(KERN_INFO "Charan_read: entry\n");

    // 2. The famous kernel "do-while(0)" pattern
    do {
        if(*offSet >= len){
            return_val = 0; // EOF reached
            break;       // Instantly jump to the end of the loop
        }
        
        if(false != copy_to_user(p_userSpaceBuffer, responseToTerminal, len)){
            return_val = -EFAULT; // Copy failed
            break;             // Instantly jump to the end of the loop
        }
        
        // If we didn't break, it means success!
        *offSet += len; 
        return_val = len;  
    } while(0); // Loop always exits after exactly one pass

    printk(KERN_INFO "Charan_read: exit\n");

    // 3. The ONE AND ONLY return statement in the function
    return return_val;
}


struct proc_ops driver_proc_ops = {
    .proc_read = Charan_read
};
 
static int __init func_module_init(void)
{
    // 
    int return_value = 0;

    printk(KERN_INFO "module_init: entery\n");

    custom_proc_node = proc_create("Charan_driver", 0, NULL, &driver_proc_ops);
    if(NULL == custom_proc_node){
        printk(KERN_INFO "module_init: SORRY I FAILED\n");
        return_value = -1;        
    }
    
    printk(KERN_INFO "module_init: exit\n");
    
    return return_value;
}



static void __exit func_module_exit(void)
{
    printk(KERN_INFO "module_exit: exit\n");

    proc_remove(custom_proc_node);

    printk(KERN_INFO "module_exit: exit\n");
}

module_init(func_module_init);
module_exit(func_module_exit);