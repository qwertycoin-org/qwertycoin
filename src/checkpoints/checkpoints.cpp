// Copyright (c) 2014-2022, The Monero Project
// Copyright (c) 2026, The Qwertycoin Project
//
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without modification, are
// permitted provided that the following conditions are met:
//
// 1. Redistributions of source code must retain the above copyright notice, this list of
//    conditions and the following disclaimer.
//
// 2. Redistributions in binary form must reproduce the above copyright notice, this list
//    of conditions and the following disclaimer in the documentation and/or other
//    materials provided with the distribution.
//
// 3. Neither the name of the copyright holder nor the names of its contributors may be
//    used to endorse or promote products derived from this software without specific
//    prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY
// EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
// MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL
// THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
// PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
// INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT,
// STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF
// THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
//
// Parts of this file are originally copyright (c) 2012-2013 The Cryptonote developers

#include "checkpoints.h"

#include "string_tools.h"
#include "storages/portable_storage_template_helper.h" // epee json include
#include "serialization/keyvalue_serialization.h"
#include <boost/system/error_code.hpp>
#include <boost/filesystem.hpp>
#include <functional>
#include <vector>

using namespace epee;

#undef MONERO_DEFAULT_LOG_CATEGORY
#define MONERO_DEFAULT_LOG_CATEGORY "checkpoints"

namespace cryptonote
{
  /**
   * @brief struct for loading a checkpoint from json
   */
  struct t_hashline
  {
    uint64_t height; //!< the height of the checkpoint
    std::string hash; //!< the hash for the checkpoint
        BEGIN_KV_SERIALIZE_MAP()
          KV_SERIALIZE(height)
          KV_SERIALIZE(hash)
        END_KV_SERIALIZE_MAP()
  };

  /**
   * @brief struct for loading many checkpoints from json
   */
  struct t_hash_json {
    std::vector<t_hashline> hashlines; //!< the checkpoint lines from the file
        BEGIN_KV_SERIALIZE_MAP()
          KV_SERIALIZE(hashlines)
        END_KV_SERIALIZE_MAP()
  };

  //---------------------------------------------------------------------------
  checkpoints::checkpoints()
  {
  }
  //---------------------------------------------------------------------------
  bool checkpoints::add_checkpoint(uint64_t height, const std::string& hash_str, const std::string& difficulty_str)
  {
    crypto::hash h = crypto::null_hash;
    bool r = epee::string_tools::hex_to_pod(hash_str, h);
    CHECK_AND_ASSERT_MES(r, false, "Failed to parse checkpoint hash string into binary representation!");

    // return false if adding at a height we already have AND the hash is different
    if (m_points.count(height))
    {
      CHECK_AND_ASSERT_MES(h == m_points[height], false, "Checkpoint at given height already exists, and hash for new checkpoint was different!");
    }
    m_points[height] = h;
    if (!difficulty_str.empty())
    {
      try
      {
        difficulty_type difficulty(difficulty_str);
        if (m_difficulty_points.count(height))
        {
          CHECK_AND_ASSERT_MES(difficulty == m_difficulty_points[height], false, "Difficulty checkpoint at given height already exists, and difficulty for new checkpoint was different!");
        }
        m_difficulty_points[height] = difficulty;
      }
      catch (...)
      {
        LOG_ERROR("Failed to parse difficulty checkpoint: " << difficulty_str);
        return false;
      }
    }
    return true;
  }
  //---------------------------------------------------------------------------
  bool checkpoints::is_in_checkpoint_zone(uint64_t height) const
  {
    return !m_points.empty() && (height <= (--m_points.end())->first);
  }
  //---------------------------------------------------------------------------
  bool checkpoints::check_block(uint64_t height, const crypto::hash& h, bool& is_a_checkpoint) const
  {
    auto it = m_points.find(height);
    is_a_checkpoint = it != m_points.end();
    if(!is_a_checkpoint)
      return true;

    if(it->second == h)
    {
      MINFO("CHECKPOINT PASSED FOR HEIGHT " << height << " " << h);
      return true;
    }else
    {
      MWARNING("CHECKPOINT FAILED FOR HEIGHT " << height << ". EXPECTED HASH: " << it->second << ", FETCHED HASH: " << h);
      return false;
    }
  }
  //---------------------------------------------------------------------------
  bool checkpoints::check_block(uint64_t height, const crypto::hash& h) const
  {
    bool ignored;
    return check_block(height, h, ignored);
  }
  //---------------------------------------------------------------------------
  //FIXME: is this the desired behavior?
  bool checkpoints::is_alternative_block_allowed(uint64_t blockchain_height, uint64_t block_height) const
  {
    if (0 == block_height)
      return false;

    auto it = m_points.upper_bound(blockchain_height);
    // Is blockchain_height before the first checkpoint?
    if (it == m_points.begin())
      return true;

    --it;
    uint64_t checkpoint_height = it->first;
    return checkpoint_height < block_height;
  }
  //---------------------------------------------------------------------------
  uint64_t checkpoints::get_max_height() const
  {
    if (m_points.empty())
      return 0;
    return m_points.rbegin()->first;
  }
  //---------------------------------------------------------------------------
  const std::map<uint64_t, crypto::hash>& checkpoints::get_points() const
  {
    return m_points;
  }
  //---------------------------------------------------------------------------
  const std::map<uint64_t, difficulty_type>& checkpoints::get_difficulty_points() const
  {
    return m_difficulty_points;
  }

  bool checkpoints::check_for_conflicts(const checkpoints& other) const
  {
    for (auto& pt : other.get_points())
    {
      if (m_points.count(pt.first))
      {
        CHECK_AND_ASSERT_MES(pt.second == m_points.at(pt.first), false, "Checkpoint at given height already exists, and hash for new checkpoint was different!");
      }
    }
    return true;
  }

  bool checkpoints::init_default_checkpoints(network_type nettype)
  {
    if (nettype == TESTNET)
    {
      ADD_CHECKPOINT2(0,     "48ca7cd3c8de5b6a4d53d2861fbdaedca141553559f9be9520068053cda8430b", "0x1");
      ADD_CHECKPOINT2(1000000, "46b690b710a07ea051bc4a6b6842ac37be691089c0f7758cfeec4d5fc0b4a258", "0x7aaad7153");
      ADD_CHECKPOINT2(1058600, "12904f6b4d9e60fd875674e07147d2c83d6716253f046af7b894c3e81da7e1bd", "0x971efd119");
      ADD_CHECKPOINT2(1450000, "87562ca6786f41556b8d5b48067303a57dc5ca77155b35199aedaeca1550f5a0", "0xa639e2930e");
      return true;
    }
    if (nettype == STAGENET)
    {
      ADD_CHECKPOINT2(0,       "76ee3cc98646292206cd3e86f74d88b4dcc1d937088645e9b0cbca84b7ce74eb", "0x1");
      ADD_CHECKPOINT2(10000,   "1f8b0ce313f8b9ba9a46108bfd285c45ad7c2176871fd41c3a690d4830ce2fd5", "0x1d73ba");
      ADD_CHECKPOINT2(550000,  "409f68cddd8e74b37469b41c1e61250d81c5776b42264f416d5d27c4626383ed", "0x5f3d4d03e");
      return true;
    }
    ADD_CHECKPOINT2(0, "4f95857586e2c66063c277370eda99cd75897d773af09f0c3cd1e22f7e87db39", "0x1");

    // Reset-1 mainnet: completed 720-block EPoSE epoch boundaries.
    ADD_CHECKPOINT2(719,  "69cf9a283099298d1ea9c71b14b0f1d73c7ca81c87e4a2303c1ea91ff8c5b68d", "0xde51cae4");
    ADD_CHECKPOINT2(1439, "019b6a911b0fd41f6e83740f1c4c3fc83f5299339b62cb532b48c97b1e2c35f1", "0x3705926df");
    ADD_CHECKPOINT2(2159, "011bdb8505cc457a3b4be6deccd8fb7fcd55849075b67cbac1f1601b034860a0", "0x7a9125791");
    ADD_CHECKPOINT2(2879, "cc954d4cb4352affc224a9191fb356932e4a9ec405e89b4932654fb1737a50d0", "0x13e28e554a");
    ADD_CHECKPOINT2(3599, "75c7cff8db59f803962fa86ab79a7429ebd3cd2025968bbe80d5744554ba35db", "0x246cae087a");
    ADD_CHECKPOINT2(4319, "b1be6607441fdd441264f5827401207e58052937f7a600287b442c1808d4160e", "0x39566a3802");
    ADD_CHECKPOINT2(5039, "55ac2256275255e99628c19e9fbfb3eb8708016a68af87f9d327f253ea150ecc", "0x4a90d5fca8");
    ADD_CHECKPOINT2(5759, "a39a08b8d95157e6ea39e33e91a2a7c1f25141db36f931911629b9e96d61737b", "0x5b4dc1a177");
    ADD_CHECKPOINT2(6479, "4c4d825d6c1d56e4a173658c7e5dd001d76050ff6b620407d74f5069f3d12996", "0x6c49228c02");
    ADD_CHECKPOINT2(7199, "5f69ac8432e5572d55a4cfca05c4cdef3964a95a09fe4b61ecb384908075072e", "0x7d83b8cccc");
    ADD_CHECKPOINT2(7919, "ae157dc07f24fb8075cfda96bcff3e0c2c303c07f09b37674465ba47a3719b9e", "0x908fdebe23");
    ADD_CHECKPOINT2(8639, "d60ea59c24852ef0c1bc12e25954550bae4592e94437182c0fc14c3755f3015c", "0xa30db806e8");
    ADD_CHECKPOINT2(9359, "1a19876876537d20a2eea9ff6bfb1e55beb9687a666737ad462c28d870a31c4c", "0xb153f7b7cd");
    ADD_CHECKPOINT2(10079, "24a4a4dca58f94bcdeac71795ce0e434023d9dfc086b72b40238dadd5f690998", "0xbb0d648773");
    ADD_CHECKPOINT2(10799, "4c9b3093213620d56a5a26bf58a2a7423e212cd2bc0483eb3c8ca84f8346f5ed", "0xc4611179c0");
    ADD_CHECKPOINT2(11519, "65abb7baad939246dc1dd9c0b5ac04f0e3cd5bc0ee1dca34a6abd873eabda935", "0xcde8b8a389");
    ADD_CHECKPOINT2(12239, "e515a18cdcb584963c19ce289ed064c8bb78d8b51920363e97847da9d6ca01dd", "0xe00312c3d8");
    ADD_CHECKPOINT2(12959, "6959c12d91fecf28a50d629ac5a2a18b37a64d7cde3a5327605792ced3f0300f", "0xfbfe2feaa0");
    ADD_CHECKPOINT2(13679, "a6b9075826b44e14aeb4c3fb2c55d440fe79ef6b5601d7655ca90f1c6ef52ff2", "0x118e0339a47");
    ADD_CHECKPOINT2(14399, "56cbd63c9d17270f553f5ecb56b211f183494e13bb225672b02dda76a7e4f9ee", "0x136f1dacfa2");
    ADD_CHECKPOINT2(15119, "7220cff68f89e75718948e2208cc61426180f5388fd2de5193d22ce284620526", "0x15a0ea5d9da");
    ADD_CHECKPOINT2(15839, "da196c6bfe5d25ca7a2c292ed7569add1a52baffd59ca2bc1b023dd4658708b2", "0x17be5c8170a");
    ADD_CHECKPOINT2(16559, "8d5f2b38f90260e2f1845e3987ec9f471bf58564b2f0d93602b7f0dbdac81f58", "0x1a52f36c67d");
    ADD_CHECKPOINT2(17279, "530dfec4570e59d75b6c91138c04b2eb1ac371f453f670c21af47cfbbdf13898", "0x1caa4ca2d0b");
    ADD_CHECKPOINT2(17999, "0872682cfa0da18a74e120a87aabfc3e577cb4788b6b205a58d93420f79bd662", "0x1ed19db6cbd");
    ADD_CHECKPOINT2(18719, "945a7de00e4b7b068126798c0ec09ec4efae8fd7ff9e674888be37bca8735ae6", "0x208d442be99");
    ADD_CHECKPOINT2(19439, "420601b1815153173c93218329123a9880b45adf119ef9ee0b23ced4dfef5457", "0x233cea81a8a");
    ADD_CHECKPOINT2(20159, "4398911ef51c5b811ec9cb1d0d5573e0daa032888e648d2591429f7a25642799", "0x24e07830570");
    ADD_CHECKPOINT2(20879, "8e47cad1a2ec1fdc5279cb1edfb4b257f29086a2028bf3288eba6947cd0771ef", "0x2600457e393");
    ADD_CHECKPOINT2(21599, "e37634450115b43429452dc120d9ee26c2aba74326c4a594db8ea1d85c31dc00", "0x2700e6d87d7");

    // First block at the EPoSE relay-hardening activation height.
    ADD_CHECKPOINT2(21600, "459877a4083844295a54c52197e2e74f9e912ca055f9262841f7ab340bac35a2", "0x27013be15c9");
    ADD_CHECKPOINT2(22319, "45b311b0a6be0cfa50661494228021d9ff9a41f00d5d18487ec4b24c54835ad1", "0x28065e5b322");
    ADD_CHECKPOINT2(23039, "cb30509efe6dbe1641578dd6a8f28944272f7281228ce4fcf00f7b6c38b78345", "0x2923e77ff2e");
    ADD_CHECKPOINT2(23759, "400d01aac8813d4266eacd95c9ad539f77f377787e5e5d09fb3d5cb8be4258ad", "0x29f548995f3");
    ADD_CHECKPOINT2(24479, "8bf8433b1bd11881acf71f750af9da264749126865fc8b170b41cc2979711e28", "0x2ad2f01f417");
    ADD_CHECKPOINT2(25199, "28d4f0c224cd7ba84ecca9c64c36763ad38cdd4b8c830b2e9a0338e719e0b19c", "0x2ba9342a571");
    ADD_CHECKPOINT2(25919, "152427834b4352c836b94620114c9594a8f1e4394669ce594b9db0b153606e23", "0x2c86a5fc17f");
    ADD_CHECKPOINT2(26639, "23f9718efdb5b8fdd84bc1378fa2a9d28c810c04dd986b19e916a93fa9560f64", "0x2d1085577ac");
    ADD_CHECKPOINT2(27359, "42be2bf41a3c6b098332203342c72c9334f5d4d84e43f822eff52e6ed7d405bf", "0x2d90b126250");
    ADD_CHECKPOINT2(28079, "97d0ba66793444def007f4884f17591900d616b1e51daa1c1268c7624893195c", "0x2de9fb17a04");
    ADD_CHECKPOINT2(28799, "ffa3bb6be59c98d8767be76da85ebade66385e0458b203eccc92d205e74a353d", "0x2e52e89879b");
    ADD_CHECKPOINT2(29519, "80f54ee182f0754ef94d22f7d8658ac25cb0a8245a02280b562f6317875adf62", "0x2f1cdceb9be");
    ADD_CHECKPOINT2(30239, "4f434aa70ce19ae392593b28919b2319be8529baf7e58ac9179ce59a3d9113e6", "0x2fe39ed0c2a");
    ADD_CHECKPOINT2(30959, "4b50223a398e534587c56de8580695900728c476dff6d7d44bf6e87577cbaaa5", "0x30b5795e2a9");
    ADD_CHECKPOINT2(31679, "0a085255605a9c1491136b16ae64e461c8b8fcb05c115911bcc6294a5d9296c8", "0x3132c3d78e4");
    ADD_CHECKPOINT2(32399, "c3c5c74783ff3101733acb48670bc8f791b628117d4850f7a8f1914866a2f640", "0x31f52a20667");
    ADD_CHECKPOINT2(33119, "91799333a921cffdaa065d2ea1119d670de814e09129cc34b52397edab492b37", "0x327f836c11a");
    ADD_CHECKPOINT2(33839, "192f57c5d37981872b2440bbfdebe7093773bd3153b42337210e095e76bca021", "0x331869fb76a");
    ADD_CHECKPOINT2(34559, "0b862c59a888914d01b7c7f8757b800d8a2078dae8565385cd4a597d7c35c489", "0x339d075d815");
    ADD_CHECKPOINT2(35279, "5f6838f2b768fb10d309b15327420eb3c13de5406cbbb7d260fb677481a1117e", "0x342797ea892");
    ADD_CHECKPOINT2(35999, "413eae32abbae5fb39c9a4c04df3e7db0d90f2123608b7c41262fca149b97a4c", "0x34dfa71e3b2");
    ADD_CHECKPOINT2(36719, "02432721ee6e051196f114d6769b228bd0540e5da55749295685bd517511ce40", "0x3571b70c25b");
    ADD_CHECKPOINT2(37439, "5cde38fc9aee89ff089be774c8b2f985378bd0af51339f590ab84c47a62e36f6", "0x36441279521");
    ADD_CHECKPOINT2(38159, "ed5542d9245a29fdc7893208cafbea22d66971333cc6f151486fe7296a149b9e", "0x371d37e8414");
    ADD_CHECKPOINT2(38879, "a6798b18d8cfe3663683999f095391f7beb8b1660a6b659e5c37830f862c1cda", "0x37bbc7b38cf");
    ADD_CHECKPOINT2(39599, "600fe37480ad24ffece86c62a5d920c77c488a25f4224c41fe31dbbcbf0d43e0", "0x3889f716982");
    ADD_CHECKPOINT2(40319, "4eb7402bd8f65f18f47af0e01b3ddb6c59a579810167c34d4ed8fdb4f81b7b57", "0x392d576be25");
    ADD_CHECKPOINT2(41039, "8d328cc39078c82ee745a1e96e35a0f7b83e263259e6d086121bd2df84555bdd", "0x3a23ce41f1a");
    ADD_CHECKPOINT2(41759, "a50c623d6a747c118821c576f70c2cb745ccd865c0cb6f30cc81c2c1f9a8a2e0", "0x3b172ed68bf");
    ADD_CHECKPOINT2(42479, "89e7d5d80e040e7b38bbf6e900c08ef75f99dbbe1293a3ae6f6591a2955ed1d1", "0x3c1ea29363c");
    ADD_CHECKPOINT2(43199, "ad3014a9ad21bfce01a453ce7bca4cc5794073a546a9d4f1712783deee27bbec", "0x3d00e5e9cc5");
    ADD_CHECKPOINT2(43919, "a638179aea900540d2ed02e5cf5aee67604264312ac8f841f93deb71274cff6d", "0x3dd0587ab2e");
    ADD_CHECKPOINT2(44639, "07ee5ea09c440dd3a86e44a0b0291ed36c79f9b62f2d3f6e86e4c1f7d57a4f38", "0x3e9dde3acbf");
    ADD_CHECKPOINT2(45359, "b531f04872e296b9401198e65df195d723b8e7b200c5ad50a78747f2c5f962f2", "0x3f5b6946c37");
    ADD_CHECKPOINT2(46079, "aac3582824fa1882188bed971080b2073cb0fb112847557d281362d9aaea3713", "0x401143e6801");
    ADD_CHECKPOINT2(46799, "5fd2107f9eac0a752340b183e9e83a074941cf0158082e92b66a1af8de2362c0", "0x40a8db37752");
    ADD_CHECKPOINT2(47519, "c6e9f1c85a81920a823a81d581d299ef03329e85a13bc4c61d3d582fb6fc0ab5", "0x413ea487e5a");
    ADD_CHECKPOINT2(48239, "a178da2bd6f44868af604aff86e62ea9156d075adca9217b62fb06328ffda669", "0x41c89ebc34a");
    ADD_CHECKPOINT2(48959, "6893730e4bbd4affd2eb64dc3de25cd279b8d40f0bfad63d69b404c22771fb08", "0x4260aec65dd");
    ADD_CHECKPOINT2(49679, "a0cd15ced4583375433b2b4b1ec361c2268dac6e2dc207d1da8fcbd1cd12f4c8", "0x42f7dc75e4f");
    ADD_CHECKPOINT2(50399, "0b09152c2c051f0fda4b2f802a1a860e0a1ab6eeec44d1a2cca991fd6976cf0c", "0x437b766483c");
    ADD_CHECKPOINT2(51119, "14aa1478f732867821d4d0dbaa04b326c98bfbae93c33597255564bf059a92e3", "0x43ec9bc623f");
    ADD_CHECKPOINT2(51839, "8a938acd7c777b06f50cb55f28fe1e2b214a28064144e45019f7e4babeccf829", "0x444e6c774ab");
    ADD_CHECKPOINT2(52559, "f9e657c868238c2186498d99acb7f9861a7dfae660340f19efa12ff8af4f9303", "0x44b82bb0809");
    ADD_CHECKPOINT2(53279, "c091572c69013a8da78af4f4d06c258d2cf47c7cbe50ed37fb0741a56decb6f4", "0x451efc7b2bc");
    ADD_CHECKPOINT2(53999, "cf192fe549b5cd16d305554fd9ab876d7cb18d3607a2715ada5821f936790d86", "0x45ac883424c");
    ADD_CHECKPOINT2(54719, "0310ff0b6e67f71f7545940b54651b8dc2c523464d6f0b43ba7ce9f7bb9376fc", "0x46de02e163a");
    ADD_CHECKPOINT2(55439, "59a8eed095387d61a0e07c22b86634b775a7e7761ea8916605d096abdcf3677f", "0x47538e63031");
    ADD_CHECKPOINT2(56159, "ffe19c3a186a75cedce20b2d58ee9aba93945293096944d215c0536a39dd201a", "0x47b23527516");
    ADD_CHECKPOINT2(56879, "c9c7d268cbe0ed0a56725715094b005b318058a6790b14127371eea806b95319", "0x48135d81c44");
    ADD_CHECKPOINT2(57599, "81f072e0b59cf02b522321f2ed3a7570aaf22cb8728434468dde2c789645543c", "0x48827c88a2f");
    ADD_CHECKPOINT2(58319, "db5150a65d30b05df81ec44c2c1a5466355d51001341967935ad61b5af493ebc", "0x48f782ba309");
    ADD_CHECKPOINT2(59039, "603c6c10ff02a8d6606c491ec02677246ba9e76e6db34f3c1888cee27d4a4a37", "0x49727d6644d");
    ADD_CHECKPOINT2(59759, "f7504943c6f9bc08450948eebcfbd79f35557464f504a922ba88cc35a83c9d67", "0x49fb3268813");
    ADD_CHECKPOINT2(60479, "1d39fb5689ab74a2405b442d67adf617c15c4babadb53cdc1b53a4772c6e022d", "0x4a904e9100e");
    ADD_CHECKPOINT2(61199, "13e42baf9d1d7f20cb3a9a55e6be4efe7b527cfa03a7e0004ec3766e0c7d6e46", "0x4b57292c028");
    ADD_CHECKPOINT2(61919, "2e3b4df2a16104a39a2ab0eff7ac1dd02607c0f41a804f0c933dcc977418d066", "0x4c11563ab99");
    ADD_CHECKPOINT2(62639, "120db4dbe4a72f52224b5d20edb261577c22d29c2a6b6caaf491b62f45286e50", "0x4caac1c1f19");
    ADD_CHECKPOINT2(63359, "ad534b864e56d7c7f6d1ba6c3c63b3c62c0bd07936afc11cae033f653ac041e8", "0x4d80a6e820a");
    ADD_CHECKPOINT2(64079, "60ae4aeb206b14fb7778bc0985b827547f2ba44848a551798176e53b02eea5fc", "0x4dfd6f1190b");
    ADD_CHECKPOINT2(64799, "52ae67c7917a3874f1fa72ada243695f6c8d0da3b0a72accf1cf24b674636cdb", "0x4e5ac7d8355");
    ADD_CHECKPOINT2(65519, "5e05099a9c118ae57380475b2c84904ecfca9024dc354bf63cd89375d4a6a5e0", "0x4eb6ebd5997");
    ADD_CHECKPOINT2(66239, "e3234dfe758526b3206705d2e89a0b7a6dd878ccc47ec8f3fafecf6f71a29ce5", "0x4f119b098af");
    ADD_CHECKPOINT2(66959, "6a714a79d866fcefcd3cb947fcdba68c8c365c823b146bcc17b304ac1e246e45", "0x4f6c793ba78");
    ADD_CHECKPOINT2(67679, "3fdc1f8dfe6dcc878ae74cda05c476681f7e74c6752c40cf66d45ac8e005349e", "0x4fbfdf42184");
    ADD_CHECKPOINT2(68399, "8ee013b900ab56d593a961d2c1df6caab1a3fc6997270bde08cfb5345f129cf3", "0x502ca5ac30f");
    ADD_CHECKPOINT2(69119, "0d3e5eec7f3779a2b03bf76c29171b4384aa35728e66eade3a1afad1a10ef201", "0x508f5873dfc");
    ADD_CHECKPOINT2(69839, "b059edeb938bbad3f9c00137e073462bc7eb78b8604d388b17d4744eef344a3e", "0x50cf4e33db2");
    ADD_CHECKPOINT2(70559, "47c52456eebd20c5f212171aec45a18b01e13f8e5ba08be5e1e359e3fa4b06f1", "0x511213111e4");
    ADD_CHECKPOINT2(71279, "1ac44caba1835756ed5f2e0678621327126d4134e393bbb85e0fca8974b17a7d", "0x5155a385f64");
    ADD_CHECKPOINT2(71999, "29ec03df18ef928d283412a2de27b12b9c2b7baa18ee03f49703211c9e0ac9b5", "0x51983a7fc3f");
    ADD_CHECKPOINT2(72719, "bc8ffaa11a431dcef5e2ed761171374cadfe5368285fb138edc16d55d12f87d2", "0x51db7530d88");
    ADD_CHECKPOINT2(73439, "5ac55ed094957731556e0a3e88c96a3756cbfbf02e5b572da7677a05970f435a", "0x520a33bf92d");
    ADD_CHECKPOINT2(74159, "e87ece9d13a9608ff115947927cce9239a47ddc205f3dd04a982c04ba63524a9", "0x522ef7e346d");
    ADD_CHECKPOINT2(74879, "d234482f3fed8e16567ea8f3214b9e6b2e36387f6b3914a3c8bb269125e7bc2c", "0x5258421ea28");
    ADD_CHECKPOINT2(75599, "5d80f9b00f42b797f655cd439fb840690172f2cf08275c7ea970d7f5b58426ff", "0x527ecede491");
    ADD_CHECKPOINT2(76319, "63bab6a3d982f6ecc27ef1b2af44013274829fd31f1eaaa6c983e5383535e3b6", "0x52961ee5bcc");
    ADD_CHECKPOINT2(77039, "10828933fd065db1008cc6a92f989d2993355870779f23bf63ec9bc587b9481f", "0x52aefe0af0c");
    return true;
  }

  bool checkpoints::load_checkpoints_from_json(const std::string &json_hashfile_fullpath)
  {
    boost::system::error_code errcode;
    if (! (boost::filesystem::exists(json_hashfile_fullpath, errcode)))
    {
      LOG_PRINT_L1("Blockchain checkpoints file not found");
      return true;
    }

    LOG_PRINT_L1("Adding checkpoints from blockchain hashfile");

    uint64_t prev_max_height = get_max_height();
    LOG_PRINT_L1("Hard-coded max checkpoint height is " << prev_max_height);
    t_hash_json hashes;
    if (!epee::serialization::load_t_from_json_file(hashes, json_hashfile_fullpath))
    {
      MERROR("Error loading checkpoints from " << json_hashfile_fullpath);
      return false;
    }
    for (std::vector<t_hashline>::const_iterator it = hashes.hashlines.begin(); it != hashes.hashlines.end(); )
    {
      uint64_t height;
      height = it->height;
      if (height <= prev_max_height) {
	LOG_PRINT_L1("ignoring checkpoint height " << height);
      } else {
	std::string blockhash = it->hash;
	LOG_PRINT_L1("Adding checkpoint height " << height << ", hash=" << blockhash);
	ADD_CHECKPOINT(height, blockhash);
      }
      ++it;
    }

    return true;
  }

  bool checkpoints::load_checkpoints_from_dns(network_type nettype)
  {
    (void)nettype;
    MINFO("Qwertycoin DNS checkpoints are disabled until QWC-owned signed checkpoint metadata is configured");
    return true;
  }

  bool checkpoints::load_new_checkpoints(const std::string &json_hashfile_fullpath, network_type nettype, bool dns)
  {
    bool result;

    result = load_checkpoints_from_json(json_hashfile_fullpath);
    if (dns)
    {
      result &= load_checkpoints_from_dns(nettype);
    }

    return result;
  }
}
