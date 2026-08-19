# VMS_DD_STRUCT_90470

## Structure Definition

| Attribute | Value |
|-----------|-------|
| Structure Name | Transponder_Pbit_Data |
| Data Type | STRUCT |
| Set By | TransponderBuiltInTests |
| Used By | HealthMonitor |
| Requirement | N/A |
| Description | Power-on Built-In Test results structure |

## Members

| Member | Type | Description |
|--------|------|-------------|
| status | UINT8 | BIT status (0=not run, 1=pass, 2=fail) |
| errorCode | UINT16 | Error code if failed |
| timestamp | UINT32 | Timestamp of last PBIT run |
