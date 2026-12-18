# Generating hashes for TRX settings

When using SmartRF Studio 8 to generate PHY settings for the TRX, a hash should be generated over the resulting 
settings file to allow using with the existing examples. The use of a hash ensures that settings are loaded and 
persisted if they are not already present, while the same settings will not be loaded again, saving boot time and 
preserving flash lifetime. If the settings used are changed, a new hash must be calculated to ensure the settings are 
re-loaded after the update.

To update the settings, use the code export in Smart RF Studio, and copy the resulting .c and .h file into the 
`rfconfig/<BOARD>` directory under the example. Then run the script `add_rcl_settings_hash.py` using Python 
version 3.7 or later, with the directory as parameter, for instance:
```
python3 $SIMPLELINK_TRX_PLUGIN_INSTALL_DIR/tools/trx/add_rcl_settings_hash.py ./rfconfig/BP_CC140XP_X_FE
```

This will generate or modify the corresponding `*_hash.h` files.

The same applies to the WiSUN delta tables used by the MDR examples. When `wisun_delta_tables_<REGION>.c` files are
found in the directory, a `wisun_delta_tables_<REGION>_hash.h` is generated with one `<array name>_HASH` define per
delta table, and a function `get_wisun_delta_table_hash_<REGION>(channelPlanId)` that returns the hash of the table
returned by `get_wisun_delta_table_<REGION>(channelPlanId)`, or `WISUN_DELTA_TABLE_HASH_INVALID` for an unknown
channel plan ID:
```
python3 $SIMPLELINK_TRX_PLUGIN_INSTALL_DIR/tools/trx/add_rcl_settings_hash.py ./wisun
```
