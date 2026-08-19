# VMS Transponder Software

Vehicle Management System - Transponder Management Software Module

## Components

- **TransponderMgmt** - Main transponder management logic (10Hz cyclic)
- **TransponderAcknowledge** - Acknowledge handling for transponder commands
- **TransponderBuiltInTests** - PBIT/CBIT health monitoring
- **TransponderIcd** - ICD encode/decode logic for ADS-B messages

## Build

```bash
make all
```

## Test

```bash
make test
```
