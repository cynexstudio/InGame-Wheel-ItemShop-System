# InGame Wheel & ItemShop System

Advanced in-game item shop and wheel of fortune package for Metin2-based game projects.

![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Python](https://img.shields.io/badge/Python-3670A0?style=for-the-badge&logo=python&logoColor=ffdd54)
![MySQL](https://img.shields.io/badge/MySQL-4479A1?style=for-the-badge&logo=mysql&logoColor=white)

## Overview

This package contains client, server, database, and UI integration files for an in-game item shop and wheel system. It is structured as an export package that can be adapted into compatible Metin2 server/client source trees.

## Features

- In-game item shop interface
- Category and sub-category based product listing
- Banner based event/category routing
- Wheel of fortune reward flow
- MySQL table structure for item shop data and logs
- Client UI integration files
- Game/db source integration files
- Locale string examples
- Optional max sell count package

## Repository Structure

```text
Binary/
  root/                  Client Python UI integration
  locale/                Client locale strings
  icon/                  Item shop icons
  itemshop_pack/         UI image assets

Server/
  mysql/                 SQL table files
  locale/                Server locale strings

Source/
  client-src/            Client source integration files
  game-src/              Game/db/common source integration files

max_sell_count/          Optional max sell count extension
ItemShop-Tutorial.txt    Integration notes and configuration examples
```

## Notes

- Review `ItemShop-Tutorial.txt` before integration.
- Adjust item IDs, reward pools, category data, and locale strings for your project.
- Test all client/server packet changes on a development environment before using them in production.

## Branding

Maintained by **Cynex Studio**.

Website: [cynexwork.com.tr](https://cynexwork.com.tr)

## License

All rights reserved. This repository is shared for portfolio and integration reference purposes unless a separate license is provided.
