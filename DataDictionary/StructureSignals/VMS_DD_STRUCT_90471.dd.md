# VMS_DD_STRUCT_90471

## Structure Definition

| Attribute | Value |
|-----------|-------|
| Structure Name | Transponder_Cbit_Data |
| Data Type | STRUCT |
| Set By | TransponderBuiltInTests |
| Used By | HealthMonitor |
| Requirement | N/A |
| Description | Continuous Built-In Test results structure |

## Members

| Member | Type | Description |
|--------|------|-------------|
| status | UINT8 | BIT status (0=not run, 1=pass, 2=fail) |
| commLinkActive | BOOL | Communication link status |
| lastCheckTime | UINT32 | Timestamp of last CBIT check |
